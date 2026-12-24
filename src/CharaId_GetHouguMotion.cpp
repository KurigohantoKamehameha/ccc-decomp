#include "game/chara_id_funcs.h"
#include "game/chara_ids.h"

extern "C" {
int CharaId_GetHouguMotion(int id)
{
    int r = -1;
    if (id == CHARA_SABER)
        r = 7;
    else if (id == CHARA_ARCHER)
        r = 7;
    else if (id == CHARA_CASTER)
        r = 7;
    else if (id == CHARA_CU_CHULAINN)
        r = 7;
    else if (id == 0x16)
        r = 7;
    else if (id == 0x17)
        r = 7;
    else if (id == CHARA_ROBIN)
        r = 7;
    else if (id == 0x19)
        r = 7;
    else if (id == 0x1B)
        r = 7;
    else if (id == 0x1C)
        r = 7;
    else if (id == 0x1D)
        r = 7;
    else if (id == CHARA_GAWAIN)
        r = 7;
    else if (id == CHARA_ELIZABETH)
        r = 7;
    else if (id == CHARA_ELIZABETH_2)
        r = 7;
    else if (id == CHARA_ELIZABETH_PARTNER)
        r = 7;
    else if (id == CHARA_MELTLILITH)
        r = 7;
    else if (id == CHARA_BB)
        r = 7;
    else if (id == CHARA_KIARA)
        r = 7;
    else if (id == CHARA_PASSIONLIP)
        r = 7;
    else if (id == CHARA_KARNA)
        r = 7;
    else if (id == CHARA_GILGAMESH)
        r = 7;
    else if (id == CHARA_ARCHER_3)
        r = 7;
    else if (id == CHARA_CASTER_3)
        r = 7;
    else if (id == CHARA_GAWAIN_2)
        r = 7;
    return r;
}
}
