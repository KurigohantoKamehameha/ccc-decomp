#include "game/save.h"
#include "game/vec.h"
#include "game/bg_field.h"
typedef struct Info {
    int f0; int f4; int f8; int fC;
    unsigned char on0; char pad0[3];
    char data[0x30];
    int f44;
    unsigned char on1; char pad1[3];
    int f4C;
    Vec3 a; Vec3 b;
    unsigned char on2; char pad2[3];
    Vec3 c;
    int on3;
} Info;

typedef struct X { int on; int f4; char data[0x30]; } X;

int Field_FindParam(int, Info *);
X *ScreenFilter_Get(void);
void *memcpy(void *, const void *, unsigned int);
void BgField_ApplyParam(BgField *o, int id)
{
    Info info;
    X *x;
    if (!Field_FindParam(id, &info)) return;
    if (info.on0) {
        g_GameState.ev[0] = info.on0;
        g_GameState.ev[1] = info.f4;
        g_GameState.ev[2] = info.f8;
        g_GameState.ev[3] = info.fC;
    }
    if (info.on1 && (x = ScreenFilter_Get()) != 0) {
        x->on = info.on1;
        x->f4 = info.f44;
        memcpy(x->data, info.data, sizeof(x->data));
    }
    if (info.on2) {
        o->fA4 = info.on2;
        o->fB0.x = info.a.x;
        o->fB0.y = info.a.y;
        o->fB0.z = info.a.z;
        o->fC0.x = info.b.x;
        o->fC0.y = info.b.y;
        o->fC0.z = info.b.z;
        o->fD0 = info.f4C;
    }
    if (info.on3) {
        o->f104.x = info.c.x;
        o->f104.y = info.c.y;
        o->f104.z = info.c.z;
    }
}
