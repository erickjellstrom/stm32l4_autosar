#include "NvM.h"
#include "NvM_Cfg.h"
#include "Fls.h"
#include "BswM.h"
#include <string.h>

#define PAGE_A        NVM_FLASH_PAGE_A
#define PAGE_B        NVM_FLASH_PAGE_B
#define PAGE_MARKER   0xC0DEC0DEu
#define REC_MAGIC     0xA55Au
#define HDR_SIZE      8u
#define NO_REC        0xFFFFu
#define ROUND8(x)     (((x) + 7u) & ~7u)

typedef struct { uint16 magic; uint8 id; uint8 rsv; uint16 len; uint16 crc; } RecHdr;   /* 8 bytes */
typedef struct { uint32 seq; uint32 marker; } PageHdr;                                  /* 8 bytes */

static uint32  activePage;
static uint32  activeSeq;
static uint32  writePos;                         /* offset of next free slot in active page */
static uint16  latest[NVM_NUM_BLOCKS];           /* offset of newest valid record, or NO_REC */
static boolean dirty[NVM_NUM_BLOCKS];
static uint8   recBuf[HDR_SIZE + ROUND8(NVM_MAX_BLOCK_LEN)];

/* ---------- helpers ---------- */

static uint16 Crc16(uint16 crc, const uint8 *d, uint32 n)       /* CCITT, poly 0x1021 */
{
    while (n--) {
        crc ^= (uint16)((uint16)(*d++) << 8);
        for (uint8 b = 0; b < 8u; b++)
            crc = (crc & 0x8000u) ? (uint16)((crc << 1) ^ 0x1021u) : (uint16)(crc << 1);
    }
    return crc;
}

static uint16 RecCrc(uint8 id, uint16 len, const uint8 *data)
{
    uint8 meta[3] = { id, (uint8)(len & 0xFFu), (uint8)(len >> 8) };
    uint16 c = Crc16(0xFFFFu, meta, sizeof meta);
    return Crc16(c, data, len);
}

static boolean IsBlank(uint32 addr, uint32 len)
{
    const uint8 *p = (const uint8 *)addr;
    while (len--) { if (*p++ != 0xFFu) return FALSE; }
    return TRUE;
}

static boolean ReadPageHdr(uint32 base, uint32 *seq)
{
    PageHdr h;
    Fls_Read(base, (uint8 *)&h, sizeof h);
    if (h.marker != PAGE_MARKER) return FALSE;
    *seq = h.seq;
    return TRUE;
}

/* Walk the active page, index the newest valid record of each block.
 * Anything unexpected stops the scan and forces a compaction on next write. */
static void ScanActive(void)
{
    uint32 pos = HDR_SIZE;

    for (uint8 i = 0; i < NVM_NUM_BLOCKS; i++) latest[i] = NO_REC;
    writePos = FLS_PAGE_SIZE;                                   /* pessimistic default */

    while ((pos + HDR_SIZE) <= FLS_PAGE_SIZE) {
        RecHdr h;
        Fls_Read(activePage + pos, (uint8 *)&h, HDR_SIZE);

        if (h.magic == 0xFFFFu) {                               /* end of log */
            if (IsBlank(activePage + pos, FLS_PAGE_SIZE - pos)) writePos = pos;
            return;
        }
        if ((h.magic != REC_MAGIC) || (h.id >= NVM_NUM_BLOCKS) ||
            (h.len != NvM_BlockDescriptor[h.id].length)) return;

        uint32 total = HDR_SIZE + ROUND8(h.len);
        if ((pos + total) > FLS_PAGE_SIZE) return;

        Fls_Read(activePage + pos + HDR_SIZE, recBuf, h.len);
        if (RecCrc(h.id, h.len, recBuf) != h.crc) return;       /* torn write */

        latest[h.id] = (uint16)pos;
        pos += total;
    }
}

/* Copy newest record of every block to the other page; header goes in LAST. */
static Std_ReturnType Compact(void)
{
    uint32 target = (activePage == PAGE_A) ? PAGE_B : PAGE_A;
    uint32 pos    = HDR_SIZE;
    uint16 newLatest[NVM_NUM_BLOCKS];

    if (Fls_Erase(target, FLS_PAGE_SIZE) != E_OK) return E_NOT_OK;

    for (uint8 i = 0; i < NVM_NUM_BLOCKS; i++) {
        newLatest[i] = NO_REC;
        if (latest[i] == NO_REC) continue;

        uint32 total = HDR_SIZE + ROUND8(NvM_BlockDescriptor[i].length);
        Fls_Read(activePage + latest[i], recBuf, total);
        if (Fls_Write(target + pos, recBuf, total) != E_OK) return E_NOT_OK;
        newLatest[i] = (uint16)pos;
        pos += total;
    }

    PageHdr h = { activeSeq + 1u, PAGE_MARKER };
    if (Fls_Write(target, (const uint8 *)&h, sizeof h) != E_OK) return E_NOT_OK;

    activePage = target;
    activeSeq++;
    writePos = pos;
    memcpy(latest, newLatest, sizeof latest);
    return E_OK;
}

static Std_ReturnType WriteRecord(uint8 id)
{
    if (id >= NVM_NUM_BLOCKS) return E_NOT_OK;

    const NvM_BlockDescriptorType *d = &NvM_BlockDescriptor[id];
    uint32 total = HDR_SIZE + ROUND8(d->length);

    if ((writePos + total) > FLS_PAGE_SIZE) {
        if (Compact() != E_OK) return E_NOT_OK;
        if ((writePos + total) > FLS_PAGE_SIZE) return E_NOT_OK;   /* config too big */
    }

    memset(recBuf, 0xFF, total);
    RecHdr h = { REC_MAGIC, id, 0xFFu, d->length, RecCrc(id, d->length, d->ramMirror) };
    memcpy(recBuf, &h, HDR_SIZE);
    memcpy(recBuf + HDR_SIZE, d->ramMirror, d->length);

    if (Fls_Write(activePage + writePos, recBuf, total) != E_OK) {
        writePos = FLS_PAGE_SIZE;            /* page may be dirty: compact next time */
        return E_NOT_OK;
    }
    latest[id] = (uint16)writePos;
    writePos  += total;
    dirty[id]  = FALSE;
    return E_OK;
}

/* ---------- public API ---------- */

Std_ReturnType NvM_Init(void)
{
    uint32 seqA = 0, seqB = 0;
    boolean vA = ReadPageHdr(PAGE_A, &seqA);
    boolean vB = ReadPageHdr(PAGE_B, &seqB);

    if (!vA && !vB) {                                           /* first boot: format */
        PageHdr h = { 1u, PAGE_MARKER };
        activePage = PAGE_A;
        activeSeq  = 1u;
        for (uint8 i = 0; i < NVM_NUM_BLOCKS; i++) latest[i] = NO_REC;
        writePos = HDR_SIZE;
        if (Fls_Erase(PAGE_A, FLS_PAGE_SIZE) != E_OK) return E_NOT_OK;
        return Fls_Write(PAGE_A, (const uint8 *)&h, sizeof h);
    }

    if (vA && (!vB || ((int32_t)(seqA - seqB) > 0))) { activePage = PAGE_A; activeSeq = seqA; }
    else                                             { activePage = PAGE_B; activeSeq = seqB; }

    ScanActive();
    return E_OK;
}

Std_ReturnType NvM_ReadAll(void)
{
    for (uint8 i = 0; i < NVM_NUM_BLOCKS; i++) {
        const NvM_BlockDescriptorType *d = &NvM_BlockDescriptor[i];
        if (latest[i] != NO_REC)
            Fls_Read(activePage + latest[i] + HDR_SIZE, (uint8 *)d->ramMirror, d->length);
        else if (d->romDefault != NULL)
            memcpy(d->ramMirror, d->romDefault, d->length);
        else
            memset(d->ramMirror, 0, d->length);
    }
    BswM_NvM_CurrentJobMode(NVM_SID_READ_ALL, NVM_REQ_OK);
    return E_OK;
}

Std_ReturnType NvM_WriteBlock(uint8 blockId) { return WriteRecord(blockId); }

Std_ReturnType NvM_WriteAll(void)
{
    Std_ReturnType ret = E_OK;
    for (uint8 i = 0; i < NVM_NUM_BLOCKS; i++)
        if (dirty[i] && (WriteRecord(i) != E_OK)) ret = E_NOT_OK;
    BswM_NvM_CurrentJobMode(NVM_SID_WRITE_ALL, (ret == E_OK) ? NVM_REQ_OK : NVM_REQ_NOT_OK);
    return ret;
}

void NvM_SetRamBlockStatus(uint8 blockId, boolean changed)
{
    if (blockId < NVM_NUM_BLOCKS) dirty[blockId] = changed;
}