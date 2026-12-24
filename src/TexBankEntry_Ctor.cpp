#include "game/tex_bank.h"

extern "C" TexBankEntry *TexBankEntry_Ctor(TexBankEntry *texBankEntry)
{
    texBankEntry->id = 0;
    return texBankEntry;
}
