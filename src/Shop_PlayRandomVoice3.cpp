#include "game/shop_funcs.h"
#include "game/sound_funcs.h"
#include "game/libc_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern int g_ShopVoices3[1];

inline unsigned short rnd()
{
    unsigned int s = (rand() * 0x343FD) + 0x269EC3;
    return (s >> 16) & 0x7FFF;
}

void Shop_PlayRandomVoice3(Shop *shop)
{
    unsigned int i = rnd() % 3u;
    int resume = 0;
    Sound_PlayVoice((SoundView *)g_Sound, g_ShopVoices3[i], 1, resume, 0, 0x7F);
}
}
