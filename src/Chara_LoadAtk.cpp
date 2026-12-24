#include "game/actor_effects.h"
#include "game/chara_funcs.h"
#include "game/enemy_atk_funcs.h"
#include "game/heap3_funcs.h"
#include "game/mem_funcs.h"
#include "game/servant_atk_funcs.h"

void Chara_LoadAtk(AttackOwner *actor)
{
    switch (Chara_GetKind((Actor *)actor)) {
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
        EnemyAtk_Get((unsigned int *)actor->attack, (int)actor->identity);
        break;
    default:
        actor->attack = 0;
        break;
    }
}
