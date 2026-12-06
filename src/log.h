#ifndef LOG_H
#define LOG_H

/* Basit dosya logu: her yazımdan sonra diske flush edilir, çökme olsa bile satırlar kaybolmaz. */
void log_open(const char *path);
void log_printf(const char *fmt, ...)
#if defined(__GNUC__)
    __attribute__((format(printf, 1, 2)))
#endif
    ;
void log_close(void);

#endif
