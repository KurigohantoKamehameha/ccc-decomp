#include "game/funcs.h"
#include "game/tex_bank.h"

struct CharaTextures {
    void *model;
    TexBankEntry bank;
};

extern "C" int TexBank_Destroy(void *);

extern "C" void Chara_FreeTextures(CharaTextures *set)
{
    if (set == 0) {
        return;
    }
    TexBank_Destroy(&set->bank);
    Mem_Free(set);
}
