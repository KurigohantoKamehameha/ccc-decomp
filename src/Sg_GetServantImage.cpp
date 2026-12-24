#include "game/save.h"
#include "game/sg_funcs.h"
#include "game/chara_ids.h"

extern "C" {
int Sg_GetServantImage(Sg *sg)
{
    int r = -1;
    switch (g_Save.chosenServantId) {
    case CHARA_SABER:
        r = 0x2580012;
        break;
    case CHARA_ARCHER:
        r = 0x2580008;
        break;
    case CHARA_CASTER:
        r = 0x258001A;
        break;
    case CHARA_GILGAMESH:
        r = 0x258000A;
        break;
    }
    return r;
}
}
