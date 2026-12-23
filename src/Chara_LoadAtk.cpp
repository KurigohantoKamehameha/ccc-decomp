#include "game/funcs.h"
#include "game/actor_effects.h"
extern "C" int Chara_GetKind(AttackOwner *);
extern "C" void *Heap3_NewTagged(unsigned int, int);
extern "C" void EnemyAtk_Get(void *, void *);

extern "C" void Chara_LoadAtk(AttackOwner *actor)
{
    switch (Chara_GetKind(actor)) {
    case 1:
        if (actor->special) {
            actor->attack = Heap3_NewTagged(58, 1);
        } else {
            actor->attack = Mem_New(58);
        }
        ServantAtk_Get(actor->attack, (int)(actor->identity));
        break;
    case 2:
        if (actor->special) {
            actor->attack = Heap3_NewTagged(54, 1);
        } else {
            actor->attack = Mem_New(54);
        }
        EnemyAtk_Get(actor->attack, actor->identity);
        break;
    default:
        actor->attack = 0;
        break;
    }
}
