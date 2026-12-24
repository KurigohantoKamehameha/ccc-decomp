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

extern void EffectModel_Delete(void *);
extern void Trail_Delete(void *);

void Slot_ClearNoFail_089498A8(O *o)
{
    if (o->f.c & 4) {
        EffectModel_Delete(o->h);
        o->h = 0;
    }
    if (o->f.c & 8)
        Trail_Delete(o->h);
    o->f.s = 0;
    o->a = -1;
    o->b = -1;
    o->c = -1;
    o->st = 2;
}
}
