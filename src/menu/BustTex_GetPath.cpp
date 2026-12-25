#include "game/bust_tex_funcs.h"

struct R {
    int a, b, c;
};

extern "C" void BustTex_FindById(struct R *, int);

int BustTex_GetPath(int a)
{
    struct R r;
    BustTex_FindById(&r, a);
    return r.c;
}
