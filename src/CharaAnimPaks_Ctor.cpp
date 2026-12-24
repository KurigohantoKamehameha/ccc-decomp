#include "game/chara_anim_paks.h"

extern "C" CharaAnimPaks *CharaAnimPaks_Ctor(CharaAnimPaks *paks)
{
    paks->file = 0;
    paks->anims = 0;
    paks->count = 0;
    return paks;
}
