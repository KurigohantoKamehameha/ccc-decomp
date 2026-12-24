#include "game/shop.h"
#include "game/flag_funcs.h"
#include "game/shop_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {

void Shop_PlayCategoryVoice(Shop *shop)
{
    int id = -1;
    switch (shop->shopkeeper) {
    case 1:
        id = 0x2A63;
        break;
    case 2:
        id = 0x2A64;
        break;
    case 3:
        id = 0x2A65;
        break;
    case 4:
        id = 0x2A66;
        break;
    case 5:
        id = 0x2A67;
        break;
    case 6:
        id = 0x2A68;
        break;
    case 7:
        if (!Flag_Get(0x58B))
            id = 0x2A6A;
        else
            id = 0x2A69;
        break;
    }
    if (id >= 0) {
        int z = 0;
        Sound_PlayVoice((SoundView *)g_Sound, (int)((char *)id), 1, z, 0, 0x7F);
    }
}
}
