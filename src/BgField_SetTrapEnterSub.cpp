#include "game/bg_field.h"

extern "C" void BgField_SetTrapEnterSub(BgField *s, int x)
{
    s->trapEnterSub = x;
}
