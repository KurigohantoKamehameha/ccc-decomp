#include "game/actor_effects.h"
extern "C" int Chara_GetKind(AttackOwner *);
extern "C" void *func_088E1A24(unsigned int, int);
extern "C" void *Mem_New(unsigned int);
extern "C" void ServantAtk_Get(void *, void *);
extern "C" void func_088245E8(void *, void *);

extern "C" void func_08826A68(AttackOwner *actor)
{
    switch (Chara_GetKind(actor)) {
    case 1:
        if (actor->special) {
            actor->attack = func_088E1A24(58, 1);
        } else {
            actor->attack = Mem_New(58);
        }
        ServantAtk_Get(actor->attack, actor->identity);
        break;
    case 2:
        if (actor->special) {
            actor->attack = func_088E1A24(54, 1);
        } else {
            actor->attack = Mem_New(54);
        }
        func_088245E8(actor->attack, actor->identity);
        break;
    default:
        actor->attack = 0;
        break;
    }
}
