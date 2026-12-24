#include "game/libc_funcs.h"
#include "game/str_funcs.h"

char *Str_FindLastChar(const char *s, char c)
{
    int len, i;
    const char *p;
    if (!s)
        return 0;
    len = strlen(s);
    p = s + len;
    for (i = 0; i < len; i++) {
        if (*p == c)
            return (char *)p;
        p--;
    }
    return 0;
}
