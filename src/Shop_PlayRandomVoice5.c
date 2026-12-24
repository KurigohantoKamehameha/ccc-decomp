#include "game/libc_funcs.h"
#include "game/shop_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern char g_ShopVoices5[1];

void Shop_PlayRandomVoice5(Shop *shop)
{
    unsigned int new_var;
    int iVar1;
    iVar1 = rand();
    new_var = 0;
    Sound_PlayVoice(g_Sound,
        *((unsigned int *)((((((((iVar1 * 0x343fd) + 0x269ec3U) >> 0x10) & 0x7fff) & 0xFFFF) % 5) * 4) +
                           ((int)g_ShopVoices5))),
        1, new_var, 0, 0x7f);
    return;
}
