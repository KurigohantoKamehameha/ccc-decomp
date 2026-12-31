#include "game/addr.h"
#include "game/bust_tex_funcs.h"

struct R {
    int a, b, c;
};

#ifdef CCC_PORT
extern "C" R BustTex_FindById(int, int);

// On the PSP a returned struct is an output pointer. Other machines pass the two in different ways.
inline void BustTex_FindById(R *out, int id)
{
    *out = BustTex_FindById(id, 0);
}
#else
extern "C" void BustTex_FindById(struct R *, int);
#endif

Addr BustTex_GetPath(int id)
{
    struct R entry;
    BustTex_FindById(&entry, id);
    return entry.c;
}
