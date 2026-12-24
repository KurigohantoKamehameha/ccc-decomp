#include "game/poem.h"
#include "game/libc_funcs.h"
#include "game/poem_funcs.h"
#include "game/poem_globals.h"

extern "C" char D_08A2E4B0[];
extern "C" char D_089BD55C[];

void *Poem_MakeDatPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&D_08A2E4B0), 0, 0x80);
    sprintf((char *)(&D_08A2E4B0), (const char *)(&D_089BD55C), (&D_089BD56C), p0->kind);
    return (&D_08A2E4B0);
}
