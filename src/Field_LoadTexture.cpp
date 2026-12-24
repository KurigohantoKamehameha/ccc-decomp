#include "game/funcs.h"

extern "C" int Field_LoadTexture(int p0, int p1)
{
    int r0 = TexBank_Load((void *)(p1), p0, 0);
    return r0;
}
