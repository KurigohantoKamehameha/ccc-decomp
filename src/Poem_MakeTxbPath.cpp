#include "game/poem.h"
#include "game/libc_funcs.h"
#include "game/poem_funcs.h"
#include "game/poem_globals.h"

extern "C" char D_08A2E5B0[];
extern "C" char D_089BD58C[];

void *Poem_MakeTxbPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&D_08A2E5B0), 0, 0x80);
    sprintf((char *)(&D_08A2E5B0), (const char *)(&D_089BD58C), (&D_089BD56C), p0->kind);
    return (&D_08A2E5B0);
}
