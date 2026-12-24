#include "game/tex_bank.h"

extern "C" TexBankEntry *TexBankEntry_Ctor(TexBankEntry *r)
{
    r->id = 0;
    return r;
}
