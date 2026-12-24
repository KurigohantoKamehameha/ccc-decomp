#include "game/libc_funcs.h"
#include "game/path_funcs.h"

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
