#include "game/poem.h"

extern "C" char D_08A2E4B0[];
extern "C" char D_089BD55C[];
extern "C" char D_089BD56C[];
extern "C" int memset(void *, int, int);
extern "C" int sprintf(void *, void *, void *, int);

extern "C" void *Poem_MakeDatPath(Poem *p0)
{
    if (p0->kind < 0) {
        return 0;
    }
    if ((p0->kind < 9) == 0) {
        return 0;
    }
    memset((&D_08A2E4B0), 0, 0x80);
    sprintf((&D_08A2E4B0), (&D_089BD55C), (&D_089BD56C), p0->kind);
    return (&D_08A2E4B0);
}
