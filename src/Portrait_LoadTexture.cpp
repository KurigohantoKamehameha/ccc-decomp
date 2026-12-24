#include "game/portrait_funcs.h"
#include "game/tex_bank_funcs.h"

void Portrait_LoadTexture(int p0, int p1, int p2, int p3)
{
    TexBank_Load((char *)p1, p0, (p3 & 0xFF));
}
