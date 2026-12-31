#include "game/ref.h"
#include "game/libc_funcs.h"
#include "game/str_funcs.h"

char *Str_FindLastChar(const char *text, char wanted)
{
    int len, i;
    const char *at;
    if (!text)
        return 0;
    len = strlen(text);
    at = text + len;
    for (i = 0; i < len; i++) {
        if (*at == wanted)
            return (char *)at;
        at--;
    }
    return 0;
}

int Str_InList(const char *text, REF(const char) * list, int count)
{
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(text, list[i]) == 0)
            return 1;
    }
    return 0;
}

char *Str_FindLast(const char *text, char wanted)
{
    int len, i;
    const char *at;
    if (!text)
        return 0;
    len = strlen(text);
    at = text + len;
    for (i = 0; i < len; i++) {
        if (*at == wanted)
            return (char *)at;
        at--;
    }
    return 0;
}
