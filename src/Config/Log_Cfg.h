/* Config/Log_Cfg.h */
#ifndef LOG_CFG_H
#define LOG_CFG_H

#define LOG_BUFFER_SIZE    1024u   /* ring buffer, MUST be a power of two */
#define LOG_LINE_MAX       128u    /* max formatted line incl. CRLF; lives on the CALLER's stack */

/* Messages above this level are removed at compile time. 0=off 1=ERROR 2=WARN 3=INFO 4=DEBUG */
#define LOG_COMPILE_LEVEL  4u

#endif
