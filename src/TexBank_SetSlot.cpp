#include "game/tex_bank_funcs.h"
#include "game/tex_bank_globals.h"

void TexBank_SetSlot(int i, int v)
{
    if (i != -1 && i >= 0 && i < 0x400)
        g_TexBankSlots[i] = v;
}
