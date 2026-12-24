#include "game/effect.h"

struct S1;

struct S1 {
    float value;
};

extern "C" int FieldEffect_UpdateTimeScale(Effect *p0, S1 *p1)
{
    p0->timeScale = p1->value;
    return 0x1;
}
