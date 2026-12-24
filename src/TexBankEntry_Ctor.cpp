#include "game/tex_bank.h"
#include "game/tex_bank_entry_funcs.h"

TexBankEntry *TexBankEntry_Ctor(TexBankEntry *texBankEntry)
{
    texBankEntry->id = 0;
    return texBankEntry;
}
