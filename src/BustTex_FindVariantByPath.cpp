#include "game/bust_tex_funcs.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"
#include "game/bust_tex_globals.h"

extern "C" {

int BustTex_FindVariantByPath(const char *name)
{
    char buf[255];
    int result = -1;
    unsigned int i;
    memset(buf, 0, 255);
    Path_StripExt(name, buf);
    Path_GetFileName(buf, buf);
    i = 0;
    const BustName *entry = g_BustNames;
    do {
        int different = strcmp(buf, entry->name);
        ++i;
        if (!different) {
            result = entry->x;
            break;
        }
        ++entry;
    } while (i < 110);
    return result;
}
}
