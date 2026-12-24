#include "game/tex_bank.h"
#include "game/chara_funcs.h"
#include "game/mem_funcs.h"

struct CharaTextures {
    void *model;
    TexBankEntry bank;
};

extern "C" int TexBank_Destroy(void *);

void Chara_FreeTextures(CharaTextures *set)
{
    if (set == 0) {
        return;
    }
    TexBank_Destroy(&set->bank);
    Mem_Free(set);
}
