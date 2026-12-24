#include "game/bg_field.h"

extern "C" void BgField_SetTrapLeaveSub(BgField *s, int x)
{
    s->trapLeaveSub = x;
}
