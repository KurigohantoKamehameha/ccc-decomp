#include "game/funcs.h"
struct Shop;
extern "C" {

extern int rand(void);
extern void *g_Sound;
extern const char *g_ShopVoices3[1];

inline unsigned short rnd()
{
    unsigned int s = (rand() * 0x343FD) + 0x269EC3;
    return (s >> 16) & 0x7FFF;
}

extern void Shop_PlayRandomVoice3(Shop *shop)
{
    int new_var;
    int new_var2;
    unsigned int i = rnd() % 3u;
    new_var = 1;
    new_var2 = 0;
    Sound_PlayVoice(g_Sound, (char *)(g_ShopVoices3[i]), new_var, new_var2, 0, 0x7F);
}
}
