#include "game/tex_bank_funcs.h"

extern "C" void TexBank_Destroy(void *);

void TexBank_Free(int x)
{
    void *p = TexBank_Get(x);
    if (p)
        TexBank_Destroy(p);
}
