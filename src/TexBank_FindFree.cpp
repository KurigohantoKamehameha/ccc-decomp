#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"

extern "C" TexBankEntry g_TexBankEntries[128];

TexBankEntry *TexBank_FindFree(int *out)
{
    int i;
    TexBankEntry *e;
    for (i = 0, e = g_TexBankEntries; i < 128; i++, e++) {
        if (e->id == -1 && e->textures == 0)
            break;
    }
    if (i == 128)
        return 0;
    if (out)
        *out = i;
    return e;
}
