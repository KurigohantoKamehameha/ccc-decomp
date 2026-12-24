#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"

extern "C" {
int CharaId_GetClass(int kind)
{
    switch (kind) {
    case CHARA_SABER:
    case CHARA_GAWAIN:
        return 0;
    case CHARA_ARCHER:
        return 1;
    case CHARA_CASTER:
        return 6;
    case CHARA_GILGAMESH:
        return 0x23;
    case CHARA_CU_CHULAINN:
        return 2;
    case 0x16:
        return 3;
    case 0x17:
        return 5;
    case CHARA_ROBIN:
        return 1;
    case 0x19:
        return 6;
    case 0x1B:
        return 2;
    case 0x1C:
        return 4;
    case 0x1D:
        return 3;
    case CHARA_PASSIONLIP:
        return 0x20;
    case CHARA_MELTLILITH:
        return 0x20;
    case CHARA_BB_MOONCANCER:
        return 0x21;
    case CHARA_BB:
        return 0x21;
    case CHARA_ELIZABETH:
        return 2;
    case CHARA_KIARA:
        return 8;
    case CHARA_ELIZABETH_2:
        return 3;
    }
    return -1;
}
}
