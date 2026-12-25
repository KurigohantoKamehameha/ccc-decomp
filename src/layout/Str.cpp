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

int Str_InList(const char *s, const char **tab, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(s, tab[i]) == 0)
            return 1;
    }
    return 0;
}

char *Str_FindLast(const char *s, char c)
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
