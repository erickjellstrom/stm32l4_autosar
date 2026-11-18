#include "Fls.h"
#include "stm32l475xx.h"
#include <string.h>

#define FLS_BANK_SIZE  0x80000u
#define FLS_END        (FLS_BASE + 0x100000u)
#define FLS_ERR_FLAGS  (FLASH_SR_OPERR | FLASH_SR_PROGERR | FLASH_SR_WRPERR | \
                        FLASH_SR_PGAERR | FLASH_SR_SIZERR | FLASH_SR_PGSERR | \
                        FLASH_SR_MISERR | FLASH_SR_FASTERR | FLASH_SR_RDERR | \
                        FLASH_SR_OPTVERR)

static void Fls_Begin(void)
{
    while (FLASH->SR & FLASH_SR_BSY) {}
    FLASH->SR = FLS_ERR_FLAGS | FLASH_SR_EOP;           /* clear stale flags */
    if (FLASH->CR & FLASH_CR_LOCK) {
        FLASH->KEYR = 0x45670123u;
        FLASH->KEYR = 0xCDEF89ABu;
    }
}

static Std_ReturnType Fls_WaitDone(void)
{
    while (FLASH->SR & FLASH_SR_BSY) {}
    uint32 sr = FLASH->SR;
    FLASH->SR = sr & (FLS_ERR_FLAGS | FLASH_SR_EOP);    /* write-1-to-clear */
    return (sr & FLS_ERR_FLAGS) ? E_NOT_OK : E_OK;
}

static void Fls_End(void)
{
    FLASH->CR |= FLASH_CR_LOCK;
    /* data cache may hold stale lines of the page we just changed */
    if (FLASH->ACR & FLASH_ACR_DCEN) {
        FLASH->ACR &= ~FLASH_ACR_DCEN;
        FLASH->ACR |=  FLASH_ACR_DCRST;
        FLASH->ACR &= ~FLASH_ACR_DCRST;
        FLASH->ACR |=  FLASH_ACR_DCEN;
    }
}

void Fls_Read(uint32 addr, uint8 *dst, uint32 length)
{
    memcpy(dst, (const void *)addr, length);
}

Std_ReturnType Fls_Erase(uint32 addr, uint32 length)
{
    if ((addr < FLS_BASE) || ((addr + length) > FLS_END) ||
        ((addr % FLS_PAGE_SIZE) != 0u) || ((length % FLS_PAGE_SIZE) != 0u)) {
        return E_NOT_OK;
    }

    Std_ReturnType ret = E_OK;
    Fls_Begin();
    while ((length != 0u) && (ret == E_OK)) {
        uint32 off  = addr - FLS_BASE;
        uint32 bank = off / FLS_BANK_SIZE;
        uint32 page = (off % FLS_BANK_SIZE) / FLS_PAGE_SIZE;

        FLASH->CR = (FLASH->CR & ~(FLASH_CR_PNB | FLASH_CR_BKER)) |
                    FLASH_CR_PER | (page << FLASH_CR_PNB_Pos) |
                    (bank ? FLASH_CR_BKER : 0u);
        FLASH->CR |= FLASH_CR_STRT;
        ret = Fls_WaitDone();
        FLASH->CR &= ~FLASH_CR_PER;

        addr   += FLS_PAGE_SIZE;
        length -= FLS_PAGE_SIZE;
    }
    Fls_End();
    return ret;
}

Std_ReturnType Fls_Write(uint32 addr, const uint8 *src, uint32 length)
{
    if ((addr < FLS_BASE) || ((addr + length) > FLS_END) ||
        ((addr & 7u) != 0u) || ((length & 7u) != 0u)) {
        return E_NOT_OK;
    }

    Std_ReturnType ret = E_OK;
    Fls_Begin();
    FLASH->CR |= FLASH_CR_PG;
    for (uint32 i = 0u; (i < length) && (ret == E_OK); i += 8u) {
        uint32 w[2];
        memcpy(w, &src[i], 8u);                         /* src may be unaligned */
        volatile uint32 *p = (volatile uint32 *)(addr + i);
        p[0] = w[0];
        p[1] = w[1];                                    /* 2nd word starts the program */
        ret = Fls_WaitDone();
    }
    FLASH->CR &= ~FLASH_CR_PG;
    Fls_End();
    return ret;
}