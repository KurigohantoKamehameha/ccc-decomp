#include "game/path_funcs.h"
#include "game/str_funcs.h"

char *Path_GetExt(const char *s)
{
    char *p = Str_FindLast(s, '.');
    if (p)
        p++;
    return p;
}
