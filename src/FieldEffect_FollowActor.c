#include "game/save.h"
#include "game/vec.h"

struct Obj0 {
    char pad0[0x90];
    short flags;
    char pad1[0xE0 - 0x92];
    void (*drawCallback)(void);
    char pad2[0x108 - 0xE4];
    float positionX;
    float positionY;
    float positionZ;
    char pad3[0x130 - 0x114];
    struct Vec4A color;
    char pad4[0x160 - 0x140];
    int key;
};
struct Obj1 {
    char pad0[0x1C];
    int flags;
    char pad1[0x40 - 0x20];
    int stateFlags;
    char pad2[0x64 - 0x44];
    int hidden;
    char pad3[0x70 - 0x68];
    int fadeStep;
    char pad4[0x1E0 - 0x74];
    struct Mat44A matrix;
};

int Event_IsActive(void);
void *memcpy(void *, const void *, unsigned int);
void Effect_SetMatrix(struct Obj0 *, struct Mat44A *);
void FieldEffect_IsVisible(void);
static inline int check_flags(struct Obj0 *a0, struct Obj1 *p1) {
    int flag = 1;
    if (a0->key != 0x022C5000 && (p1->flags & 0x20)) flag = 0;
    if (p1->stateFlags & 0x4000) flag = 0;
    if (!(g_GameState.flags & 0x40)) {
        if (!(p1->flags & 0x1000) && (p1->flags & 4) && !Event_IsActive()) flag = 0;
    } else {
        if (!(p1->flags & 0x1000) && (p1->flags & 4)) flag = 0;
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
    col.w = 1.0f - (float)p1->fadeStep / 5.0f;
    a0->color = col;
    if (a0->flags & 0x20) {
        struct Mat44A m;
        memcpy(&m, &p1->matrix, 0x40);
        m.m[3][0] += a0->positionX;
        m.m[3][1] += a0->positionY;
        m.m[3][2] += a0->positionZ;
        Effect_SetMatrix(a0, &m);
    }
    if (!flag || p1->fadeStep == 5) {
        a0->drawCallback = FieldEffect_IsVisible;
        switch (p1->hidden) { case 0: return 1; }
    } else {
        a0->drawCallback = 0;
        switch (p1->hidden) { case 0: return 1; }
    }
    return 0;
}
