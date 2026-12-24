#include "game/bg_field.h"

extern "C" void BgField_SetTrapLeaveSub(BgField *bgField, int x)
{
    bgField->trapLeaveSub = x;
}
