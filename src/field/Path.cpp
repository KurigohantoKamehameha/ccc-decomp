#include "game/libc_funcs.h"
#include "game/path_funcs.h"
#include "game/str_funcs.h"

char *Path_GetExt(const char *s)
{
    char *p = Str_FindLast(s, '.');
    if (p)
        p++;
    return p;
}

char *Path_StripExt(const char *s, char *d)
{
    int n = strlen(s);
    int i;
    for (i = 0; i < n; i++) {
        char c = *(const char *)((int)s + i);
        if (c == 0x2E)
            break;
        d[i] = c;
    }
    d[i] = 0;
    return d;
}

char *Path_GetDir(const char *p, char *d)
{
    int n = strlen(p);
    int i;
    strcpy(d, p);
    for (i = n - 1; i >= 0; i--) {
        char c = *(const char *)((int)p + i);
        if (c == 0x5C || c == 0x2F) {
            d[i] = 0;
            break;
        }
    }
    return d;
}

char *Path_GetFileName(const char *p, char *d)
{
    int found = 0;
    int n = strlen(p);
    int i;
    for (i = n - 1; i > 0; i--) {
        char c = *(const char *)((int)p + i);
        if (c == 0x5C || c == 0x2F) {
            found = 1;
            break;
        }
    }
    if (found)
        i++;
    strcpy(d, (const char *)((int)p + i));
    return d;
}
