#include "game/save.h"
#include "game/vec.h"

struct Obj0 {
    char pad0[0x90];
    short f90;
    char pad1[0xE0 - 0x92];
    void (*fE0)(void);
    char pad2[0x108 - 0xE4];
    float f108;
    float f10C;
    float f110;
    char pad3[0x130 - 0x114];
    struct Vec4A f130;
    char pad4[0x160 - 0x140];
    int f160;
};
struct Obj1 {
    char pad0[0x1C];
    int f1C;
    char pad1[0x40 - 0x20];
    int f40;
    char pad2[0x64 - 0x44];
    int f64;
    char pad3[0x70 - 0x68];
    int f70;
    char pad4[0x1E0 - 0x74];
    struct Mat44A f1E0;
};

int Event_IsActive(void);
void *memcpy(void *, const void *, unsigned int);
void Effect_SetMatrix(struct Obj0 *, struct Mat44A *);
void FieldEffect_IsVisible(void);
static inline int check_flags(struct Obj0 *a0, struct Obj1 *p1) {
    int flag = 1;
    if (a0->f160 != 0x022C5000 && (p1->f1C & 0x20)) flag = 0;
    if (p1->f40 & 0x4000) flag = 0;
    if (!(g_GameState.flags & 0x40)) {
        if (!(p1->f1C & 0x1000) && (p1->f1C & 4) && !Event_IsActive()) flag = 0;
    } else {
        if (!(p1->f1C & 0x1000) && (p1->f1C & 4)) flag = 0;
    }
    return flag;
}
int FieldEffect_FollowActor(struct Obj0 *a0, struct Obj1 *a1) {
    struct Obj1 *p1 = a1;
    int flag = check_flags(a0, p1);
    struct Vec4A col;
    struct Vec4A *pc = &col;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = 1.0f - (float)p1->f70 / 5.0f;
    a0->f130 = col;
    if (a0->f90 & 0x20) {
        struct Mat44A m;
        memcpy(&m, &p1->f1E0, 0x40);
        m.m[3][0] += a0->f108;
        m.m[3][1] += a0->f10C;
        m.m[3][2] += a0->f110;
        Effect_SetMatrix(a0, &m);
    }
    if (!flag || p1->f70 == 5) {
        a0->fE0 = FieldEffect_IsVisible;
        switch (p1->f64) { case 0: return 1; }
    } else {
        a0->fE0 = 0;
        switch (p1->f64) { case 0: return 1; }
    }
    return 0;
}
