#include "game/save.h"
#include "game/vec.h"
#include "game/effect.h"
#include "game/actor.h"
#include "game/game_flags.h"

extern "C" {
int Event_IsActive(void);
void *memcpy(void *, const void *, unsigned int);
void Effect_SetMatrix(struct Effect *, struct Mat44A *);
void FieldEffect_IsVisible(void);

static inline int check_flags(struct Effect *a0, struct Actor *p1)
{
    int flag = 1;
    if (a0->key != 0x022C5000 && (p1->flags & 0x20))
        flag = 0;
    if (p1->stateFlags & 0x4000)
        flag = 0;
    if (!(g_GameState.flags & GAME_DUNGEON)) {
        if (!(p1->flags & 0x1000) && (p1->flags & 4) && !Event_IsActive())
            flag = 0;
    } else {
        if (!(p1->flags & 0x1000) && (p1->flags & 4))
            flag = 0;
    }
    return flag;
}

int FieldEffect_FollowActor(struct Effect *a0, struct Actor *a1)
{
    struct Actor *p1 = a1;
    int flag = check_flags(a0, p1);
    struct Vec4A col;
    struct Vec4A *pc = &col;
    col.x = 1.0f;
    col.y = 1.0f;
    col.z = 1.0f;
    col.w = 1.0f - (float)p1->fadeStep / 5.0f;
    (*(Vec4A *)&a0->color) = col;
    if (a0->flags & 0x20) {
        struct Mat44A m;
        memcpy(&m, ((Mat44A *)&p1->right), 0x40);
        m.m[3][0] += a0->position.x;
        m.m[3][1] += a0->position.y;
        m.m[3][2] += a0->position.z;
        Effect_SetMatrix(a0, &m);
    }
    if (!flag || p1->fadeStep == 5) {
        a0->drawCallback = FieldEffect_IsVisible;
        switch (p1->hidden) {
        case 0:
            return 1;
        }
    } else {
        a0->drawCallback = 0;
        switch (p1->hidden) {
        case 0:
            return 1;
        }
    }
    return 0;
}
}
