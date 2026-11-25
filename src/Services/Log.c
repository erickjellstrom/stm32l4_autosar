/* Services/Log.c
 *
 * Producers (any thread, or ISR) : format into a local buffer, then copy the whole line into the
 *                                  ring buffer inside a short critical section. All-or-nothing.
 * Consumer (USART1 TX interrupt) : pulls one byte at a time via Log_GetNextTxByte().
 * Nothing ever blocks: if the ring is full the line is dropped and counted.
 */
#include "Log.h"
#include "Uart.h"
#include "tx_api.h"
#include <stdarg.h>
#include <stdio.h>

#define MASK  (LOG_BUFFER_SIZE - 1u)
#if (LOG_BUFFER_SIZE & (LOG_BUFFER_SIZE - 1u)) != 0u
#error "LOG_BUFFER_SIZE must be a power of two"
#endif

static uint8           ring[LOG_BUFFER_SIZE];
static volatile uint32 head;        /* written by producers (inside critical section) */
static volatile uint32 tail;        /* written by the UART ISR only */
static volatile uint32 dropped;

static const char lvlChar[] = { '-', 'E', 'W', 'I', 'D' };

void Log_Init(void)
{
    head = 0u; tail = 0u; dropped = 0u;
}

uint32 Log_GetDroppedCount(void) { return dropped; }
boolean Log_Pending(void)        { return (head != tail) ? TRUE : FALSE; }

/* All-or-nothing copy into the ring. Returns TRUE if stored. */
static boolean Enqueue(const uint8 *d, uint32 n, boolean countDrop)
{
    boolean ok;
    UINT ps = tx_interrupt_control(TX_INT_DISABLE);

    ok = (n <= (LOG_BUFFER_SIZE - (head - tail)));
    if (ok) {
        uint32 h = head;
        for (uint32 i = 0u; i < n; i++) ring[(h + i) & MASK] = d[i];
        head = h + n;
        Uart_TxKick();                       /* inside the critical section: no lost wake-up */
    } else if (countDrop) {
        dropped++;
    }
    tx_interrupt_control(ps);
    return ok;
}

Std_ReturnType Log_GetNextTxByte(uint8 *byte)      /* ISR context */
{
    uint32 t = tail;
    if (t == head) return E_NOT_OK;
    *byte = ring[t & MASK];
    tail = t + 1u;
    return E_OK;
}

static void ReportDropped(void)
{
    UINT ps = tx_interrupt_control(TX_INT_DISABLE);
    uint32 d = dropped;
    dropped = 0u;
    tx_interrupt_control(ps);
    if (d == 0u) return;

    char msg[40];
    int n = snprintf(msg, sizeof msg, "[LOG] %lu line(s) dropped\r\n", (unsigned long)d);
    if (!Enqueue((const uint8 *)msg, (uint32)n, FALSE)) {          /* still full: put the count back */
        ps = tx_interrupt_control(TX_INT_DISABLE);
        dropped += d;
        tx_interrupt_control(ps);
    }
}

void Log_Write(Log_LevelType lvl, const char *tag, const char *fmt, ...)
{
    char line[LOG_LINE_MAX];
    unsigned long ms = (unsigned long)tx_time_get() * (1000ul / TX_TIMER_TICKS_PER_SECOND);

    if ((lvl == LOG_LVL_OFF) || ((unsigned)lvl > (unsigned)LOG_LVL_DEBUG)) return;

    ReportDropped();

    int n = snprintf(line, sizeof line, "[%5lu.%03lu] %c %-6s ", ms / 1000ul, ms % 1000ul, lvlChar[lvl], tag);
    if (n < 0) return;
    if ((unsigned)n > (sizeof line - 3u)) n = (int)(sizeof line - 3u);

    va_list ap;
    va_start(ap, fmt);
    int m = vsnprintf(&line[n], sizeof line - (unsigned)n - 2u, fmt, ap);   /* leave room for CRLF */
    va_end(ap);
    if (m < 0) m = 0;
    if ((unsigned)m > (sizeof line - (unsigned)n - 3u)) m = (int)(sizeof line - (unsigned)n - 3u);  /* truncated */
    n += m;

    line[n++] = '\r';
    line[n++] = '\n';
    (void)Enqueue((const uint8 *)line, (uint32)n, TRUE);
}

/* Backend for printf()/puts(): stores into the same ring, translating "\n" -> "\r\n". */
void Log_WriteRaw(const char *data, uint32 len)
{
    uint8 chunk[64];
    uint32 n = 0u;

    for (uint32 i = 0u; i < len; i++) {
        if (data[i] == '\n') chunk[n++] = '\r';
        chunk[n++] = (uint8)data[i];
        if ((n >= (sizeof chunk - 1u)) || (i == (len - 1u))) {
            (void)Enqueue(chunk, n, TRUE);
            n = 0u;
        }
    }
}
