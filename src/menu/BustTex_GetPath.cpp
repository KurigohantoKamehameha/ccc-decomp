#include "game/bust_tex_funcs.h"

struct R {
    int a, b, c;
};

extern "C" void BustTex_FindById(struct R *, int);

int BustTex_GetPath(int id)
{
    struct R entry;
    BustTex_FindById(&entry, id);
    return entry.c;
}
