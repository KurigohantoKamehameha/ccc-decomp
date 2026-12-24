#include "game/bg_sound_bank_list_funcs.h"

extern "C" {
int BgSoundBankList_GetCopyTag(void)
{
    volatile char new_var;
    new_var = 0;
    return new_var;
}
}
