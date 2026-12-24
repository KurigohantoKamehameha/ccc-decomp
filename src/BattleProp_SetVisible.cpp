#include "game/battle_prop.h"

extern "C" void BattleProp_SetVisible(BattleProp *prop, unsigned char visible)
{
    prop->visible = visible;
}
