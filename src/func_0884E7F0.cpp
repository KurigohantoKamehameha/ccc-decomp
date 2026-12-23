#include "game/battle.h"

extern "C" {
struct Arg { int w[35]; };
struct Cfg { int f50, f54, f58[4], f68[4], f78[4], f88[4], f98[4], fA8[4], fB8, fBC, fC0, fC4, fC8, fCC[4]; };
extern void *D_08A29A48;
extern void *D_08A27468;
void Field_SetEnabled(int, int);
void List_PushBack(void *, Battle *);
void Task_SetPriority(Battle *, int);
void func_0882C544(void *, float);
void func_0882E114(void *, float);
void func_0882DF44(void *);
void func_0884EB4C(Battle *);
void func_088352CC(Battle *);
void func_0884DC30(Battle *, int);
void func_0884E7F0(Battle *b, Arg *arg)
{
    Field_SetEnabled(0, 1);
    List_PushBack(D_08A29A48, b);
    Task_SetPriority(b, 2);
    func_0882C544(D_08A27468, 0.785398185f);
    func_0882E114(D_08A27468, 0.0f);
    func_0882DF44(D_08A27468);
    func_0884EB4C(b);
    g_Battle = b;
    for (int i = 0; i < 4; i++) {
        b->units[i] = 0;
        b->f3FC[i] = 0;
    }
    b->f50 = -1;
    b->flags = 0;
    for (int i = 0; i < 4; i++) {
        b->slotIds[i] = -1;
        b->f68[i] = -1;
        b->fCC[i] = 0;
        b->f88[i] = -1;
        b->f98[i] = 1;
        b->fA8[i] = -1;
        b->f78[i] = 0;
    }
    b->fB8 = 0x82;
    b->fBC = 0;
    *(Arg *)&b->f50 = *arg;
    b->fC0 = 0;
    b->fC4 = 0;
    b->fC8 = 0;
    func_088352CC(b);
    func_0884DC30(b, 0);
    for (int i = 0; i < 2; i++) {
        b->f3D4[i] = 0;
        b->f3D8[i] = 0;
        for (int j = 0; j < 6; j++) {
            b->side[i].f18[j] = 0;
            b->side[i].fC7[j] = 0;
        }
    }
    b->fC8 |= 1;
}
}
