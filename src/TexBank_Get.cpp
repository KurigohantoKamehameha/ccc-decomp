#include "game/tex_bank.h"
#include "game/tex_bank_funcs.h"

extern "C" int g_TexBankSlots[0x400];
extern "C" TexBankEntry g_TexBankEntries[128];

TexBankEntry *TexBank_Get(int id)
{
    int k;
    if (id == -1 || id < 0 || id >= 0x400)
        return 0;
    k = g_TexBankSlots[id];
    if (k == -1) {
        int i;
        TexBankEntry *e;
        for (i = 0, e = g_TexBankEntries; i < 128; i++, e++) {
            if (e->id == id)
                return e;
        }
        return 0;
    }
    return &g_TexBankEntries[k];
}
