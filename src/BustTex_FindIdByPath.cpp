#include "game/bust_tex_funcs.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"

struct N {
    int id;
    const char *name;
    int x;
};

extern "C" N g_BustNames[1];

int BustTex_FindIdByPath(const char *s)
{
    char b[0x100];
    int r = -1;
    memset(b, 0, 0xFF);
    Path_StripExt(s, b);
    Path_GetFileName(b, b);
    for (unsigned i = 0; i < 0x6E; i++) {
        if (strcmp(b, g_BustNames[i].name) == 0) {
            r = g_BustNames[i].id;
            break;
        }
    }
    return r;
}
