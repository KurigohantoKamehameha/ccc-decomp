#include "game/effect_model_funcs.h"
#include "game/slot_funcs.h"
#include "game/trail_funcs.h"

extern "C" {
typedef union F {
    short s;
    signed char c;
} F;

typedef struct O {
    char p[0x1A4];
    void *h;
    char p1A8[0x23C - 0x1A8];
    F f;
    short a, b, c;
    int st;
} O;

void Slot_ClearNoFail_089498A8(Item *o)
{
    if (((O *)o)->f.c & 4) {
        EffectModel_Delete((EffectModel *)(((O *)o)->h));
        ((O *)o)->h = 0;
    }
    if (((O *)o)->f.c & 8)
        Trail_Delete((Trail *)(((O *)o)->h));
    ((O *)o)->f.s = 0;
    ((O *)o)->a = -1;
    ((O *)o)->b = -1;
    ((O *)o)->c = -1;
    ((O *)o)->st = 2;
}
}
