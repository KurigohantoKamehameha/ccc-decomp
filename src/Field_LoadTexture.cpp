#include "game/field_funcs.h"
#include "game/tex_bank_funcs.h"

int Field_LoadTexture(int p0, int p1)
{
    int r0 = TexBank_Load((char *)p1, p0, 0);
    return r0;
}
