#include "game/info_matrix_funcs.h"

extern "C" {
struct O {
    char p[0x214];
    float pulse;
    float pulseStep;
};

void InfoMatrix_UpdatePulse(void *oArg)
{
    O *o = (O *)oArg;
    float v;
    o->pulse += o->pulseStep;
    v = o->pulse;
    if (!(v < 255.0f)) {
        o->pulseStep = -o->pulseStep;
        o->pulse = 255.0f;
    } else if (v <= 0.0f) {
        o->pulseStep = -o->pulseStep;
        o->pulse = 0.0f;
    }
}
}
