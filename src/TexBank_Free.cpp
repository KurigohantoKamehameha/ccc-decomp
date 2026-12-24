#include "game/tex_bank_funcs.h"

void TexBank_Free(int x)
{
    void *p = TexBank_Get(x);
    if (p)
        TexBank_Destroy((TexBankEntry *)p);
}
