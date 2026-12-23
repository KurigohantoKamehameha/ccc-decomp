#include "game/save.h"
#include "game/vec.h"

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
typedef struct O { char pad[0xA4]; int on; char pad1[8]; Vec3 a; char pad2[4]; Vec3 b; char pad3[4]; int fD0; char pad4[0x104 - 0xD4]; Vec3 c; } O;
int Field_FindParam(int, Info *);
X *ScreenFilter_Get(void);
void *memcpy(void *, const void *, unsigned int);
void BgField_ApplyParam(O *o, int id)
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
        o->on = info.on2;
        o->a.x = info.a.x;
        o->a.y = info.a.y;
        o->a.z = info.a.z;
        o->b.x = info.b.x;
        o->b.y = info.b.y;
        o->b.z = info.b.z;
        o->fD0 = info.f4C;
    }
    if (info.on3) {
        o->c.x = info.c.x;
        o->c.y = info.c.y;
        o->c.z = info.c.z;
    }
}
