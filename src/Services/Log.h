/* Services/Log.h - buffered logger (Dlt-like): format in caller, drain by UART interrupt */
#ifndef LOG_H
#define LOG_H
#include "Std_Types.h"
#include "Log_Cfg.h"

typedef enum { LOG_LVL_OFF = 0, LOG_LVL_ERROR, LOG_LVL_WARN, LOG_LVL_INFO, LOG_LVL_DEBUG } Log_LevelType;

void   Log_Init(void);
void   Log_Write(Log_LevelType lvl, const char *tag, const char *fmt, ...)
           __attribute__((format(printf, 3, 4)));
void   Log_WriteRaw(const char *data, uint32 len);      /* printf/_write backend, '\n' -> "\r\n" */
uint32 Log_GetDroppedCount(void);
boolean Log_Pending(void);                               /* TRUE while bytes are still queued */

/* Called by the Uart driver from its ISR */
Std_ReturnType Log_GetNextTxByte(uint8 *byte);

#define LOG_ERROR(tag, ...)  do { if (LOG_COMPILE_LEVEL >= 1u) Log_Write(LOG_LVL_ERROR, (tag), __VA_ARGS__); } while (0)
#define LOG_WARN(tag, ...)   do { if (LOG_COMPILE_LEVEL >= 2u) Log_Write(LOG_LVL_WARN,  (tag), __VA_ARGS__); } while (0)
#define LOG_INFO(tag, ...)   do { if (LOG_COMPILE_LEVEL >= 3u) Log_Write(LOG_LVL_INFO,  (tag), __VA_ARGS__); } while (0)
#define LOG_DEBUG(tag, ...)  do { if (LOG_COMPILE_LEVEL >= 4u) Log_Write(LOG_LVL_DEBUG, (tag), __VA_ARGS__); } while (0)

#endif
