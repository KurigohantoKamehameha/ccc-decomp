#include "game/bg_field.h"

extern "C" void BgField_SetTrapEnterSub(BgField *bgField, int x)
{
    bgField->trapEnterSub = x;
}
