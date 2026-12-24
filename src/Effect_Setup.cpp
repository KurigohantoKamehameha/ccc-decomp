#include "game/effect_funcs.h"

extern "C" {
typedef struct F {
    unsigned short lo : 7, f7 : 1, f8 : 1, f9 : 1, f10 : 1, f11 : 1, hi : 4;
} F;

typedef struct O {
    int a;
    int b;
    int c;
    float t;
    char pad[0x90 - 0x10];

    union {
        short all;
        F f;
    } u;

    char pad2[0xD4 - 0x92];
    int d4;
} O;

unsigned char func_089560A4(int);
void Effect_CreateTracks(O *);

int Effect_Setup(Effect *effect, int a, int b, int c, int d)
{
    O *o = (O *)effect;
    if (a == 0 || b == 0)
        return 0;
    o->a = a;
    o->t = 0.0f;
    o->b = b;
    o->c = c;
    o->d4 = 0;
    o->u.all = 0;
    o->u.f.f7 = func_089560A4(b);
    o->u.f.f8 = (unsigned short)d;
    o->u.f.f11 = 0;
    o->u.f.f10 = 1;
    Effect_CreateTracks(o);
    return 1;
}
}
