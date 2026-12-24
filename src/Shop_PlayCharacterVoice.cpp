#include "game/funcs.h"
#include "game/save.h"
struct Shop;

extern "C" {
extern void *g_Sound;

void Shop_PlayCharacterVoice(Shop *shop)
{
    int id = 0x2A61;
    int z = 0;
    if (g_Save.servantId == 20)
        id = 0x2A62;
    Sound_PlayVoice(g_Sound, (char *)id, 1, z, 0, 0x7F);
}
}
