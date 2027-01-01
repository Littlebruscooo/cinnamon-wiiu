// Platform hook for the upstream logger: prints to the OSReport debug log.
#include "log.h"
#include <coreinit/debug.h>
#include <stdarg.h>
#include <stdio.h>

void platformLog(const logType type, const char *format, va_list va) {
    char buffer[512];
    (void) type;
    vsnprintf(buffer, sizeof(buffer), format, va);
    OSReport("%s", buffer);
}
