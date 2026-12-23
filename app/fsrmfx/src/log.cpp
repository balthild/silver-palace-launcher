#include "log.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

// The game runs as a child of the hidden official launcher, so its stderr goes nowhere useful. silverctl passes
// FSRMFX_LOG (a Z:\ path into the launcher's logs folder); lines go there and to stderr.
void mfx_log(const char* fmt, ...)
{
    static SRWLOCK lock = SRWLOCK_INIT;
    char line[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof line, fmt, ap);
    va_end(ap);
    fprintf(stderr, "fsrmfx: %s\n", line);
    fflush(stderr);
    const wchar_t* path = _wgetenv(L"FSRMFX_LOG");
    if (!path || !*path) return;
    AcquireSRWLockExclusive(&lock);
    if (FILE* f = _wfopen(path, L"a")) {
        time_t t = time(nullptr);
        char ts[32];
        strftime(ts, sizeof ts, "%Y-%m-%d %H:%M:%S", localtime(&t));
        fprintf(f, "%s pid %lu: %s\n", ts, GetCurrentProcessId(), line);
        fclose(f);
    }
    ReleaseSRWLockExclusive(&lock);
}
