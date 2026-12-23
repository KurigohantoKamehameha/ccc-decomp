#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"
#include "game/vec.h"

struct EntryE0 {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    char pad18[0x2C];
    char *f44;
    char pad48[0x8C];
    void *fD4;
    int fD8;
    int fDC;
};
struct Obj8E0 {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    char pad18[0x2C];
    char *f44;
    int f48;
    void *f4C;
    char pad50[0x28];
    int f78;
    struct EntryE0 *f7C;
    char pad80[0x54];
    struct Obj8E0 *fD4;
    int fD8;
    int fDC;
    int fE0;
    int fE4;
    int fE8;
    int fEC;
    int fF0;
    int fF4;
    int fF8;
    int fFC;
    int f100[8];
    char pad120[0x40];
    int f160;
    int f164;
    int f168;
    int f16C;
    struct Vec3W f170;
    struct Vec3W f180;
    struct Vec3W f190;
    int f1A0;
    float f1A4;
    float f1A8;
    float f1AC;
    float f1B0;
    float f1B4;
    int f1B8;
    char pad1BC[0x14];
    int f1D0;
    int f1D4;
    int f1D8;
    int f1DC;
    int f1E0;
    char pad1E4[0x4C];
    struct Obj8E0 *f230;
    char pad234[0xC];
};
extern void *g_FieldObjPool;
extern struct EntryE0 g_FieldObjScripts[1];
struct Obj8E0 *FixedPool_Take(void *);
void *memset(void *, int, unsigned int);
int func_08805B2C(void);
struct Obj8E0 *FieldObj_New(struct Obj8E0 *a0, int a1, int a2, struct Vec3W *a3, struct Vec3W *t0, struct Vec3W *t1, int t2, int t3) {
    struct Obj8E0 *o = FixedPool_Take(g_FieldObjPool);
    struct EntryE0 *subs;
    int i;
    if (o) {
        memset(o, 0, sizeof(struct Obj8E0));
        o->fEC = t2;
        o->fF0 = 0;
        o->fE0 = a2;
        o->fE4 = a1;
        o->fE8 = -1;
        o->fF4 = -1;
        o->fF8 = func_08805B2C();
        o->f168 = t3;
        o->f100[0] = -1;
        o->f100[1] = -1;
        o->f100[2] = -1;
        o->f100[3] = -1;
        o->f100[4] = -1;
        o->f100[5] = -1;
        o->f100[6] = -1;
        o->f100[7] = -1;
        o->f160 = -1;
        o->f164 = -1;
        o->f170 = *a3;
        o->f180 = *t0;
        o->f190 = *t1;
        o->f1A0 = 0;
        o->f44 = g_FieldObjScripts[a1].f44;
        o->fD4 = o;
        o->f14 = 0;
        o->f10 = 0;
        o->f1A8 = 25.0f;
        o->f1AC = 1.0f;
        o->f1B0 = 0.0f;
        o->f1B4 = 0.0f;
        o->f1A4 = 0.5f;
        o->f1B8 = 0;
        o->f1D0 = 0;
        o->f1D4 = 0;
        o->f1DC = 0;
        o->f1E0 = 0;
        subs = (struct EntryE0 *)(o + 1);
        o->f7C = subs;
        o->f78 = 2;
        o->f04 = 0x100;
        for (i = 0; i < o->f78; i++) {
            o->f7C[i].f08 = 0;
            o->f7C[i].fD4 = o;
            o->f7C[i].f44 = o->f44;
            o->f7C[i].f14 = 0;
            o->f7C[i].f10 = 0;
            o->f7C[i].f04 = 0x100;
        }
        { void *p4c = subs + 2; o->f48 = 8; o->f4C = p4c; } Script_PrepareSub((Script *)o, (int)((void **)(o->f44 + 0xC))[a2]);
        if (!(t2 & 2)) {
            o->f230 = o;
            DList_InsertAfter(&a0->f230, &o->f230);
        }
    }
    return o;
}
