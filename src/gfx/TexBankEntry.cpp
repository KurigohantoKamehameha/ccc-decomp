#include "game/tex_bank.h"
#include "game/tex_bank_entry_funcs.h"

void TexBankEntry_Reset(ActorTextures *actorTextures)
{
    int *words = (int *)actorTextures;
    if (words) {
        words[0] = -1;
        words[1] = 0;
        words[2] = 0;
        words[3] = 0;
    }
}

TexBankEntry *TexBankEntry_Ctor(TexBankEntry *texBankEntry)
{
    texBankEntry->id = 0;
    return texBankEntry;
}
