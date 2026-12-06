#include "log.h"

#include <stdarg.h>
#include <stdio.h>

static FILE *g_log = NULL;

void log_open(const char *path)
{
    log_close();
    g_log = fopen(path, "w");
}

void log_printf(const char *fmt, ...)
{
    va_list ap;

    if (!g_log)
        return;
    va_start(ap, fmt);
    vfprintf(g_log, fmt, ap);
    va_end(ap);
    fflush(g_log);
}

void log_close(void)
{
    if (g_log) {
        fclose(g_log);
        g_log = NULL;
    }
}
