#include "game/model.h"

extern "C" {

int Model_PlayMotion(Model *, int, int, unsigned char, unsigned char, float);

void Model_PlayMotionRange(
    Model *o, int a1, int a2, unsigned char a3, unsigned char a4, float f0, float f1, float f2, float f3)
{
    Model_PlayMotion(o, a1, a2, a3, a4, f0);
    o->speedScale = f2;
    o->rangeStart = f0;
    o->rangeEnd = f1;
    if (a4 != 0 && f3 >= 0.0f) {
        o->blend = f3;
    }
}
}
