extern "C" {
#include "game/battle.h"
#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/chara_ids.h"

void Actor_ShowWeapon(Actor *, int, int);
void Actor_SetHands(Actor *, int, int, unsigned char);
void Actor_SelectFace(Actor *, int);

void BattleUnit_ResetWeapons(BattleUnit *unit, int arg1)
{
    BattleUnit *unitValue = unit;
    BattleUnit *unitValueValue = unitValue;
    int q_kind = unitValue->kind;
    if (q_kind == CHARA_ARCHER) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 0, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 3, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 4, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 5, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 6, 0);
    } else if (q_kind == CHARA_GILGAMESH) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 0, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 3, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 4, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 5, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 6, 0);
    } else if (q_kind == CHARA_KARNA) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 2, 0);
    } else if (q_kind == 22) {
        Actor_ShowWeapon(((Actor *)unitValue->actor), 0, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 0);
    } else if (Chara_GetKind(((Actor *)unitValue->actor)) == 1) {
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 0, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->actor, 2, 1);
    }
    Actor_SetHands((Actor *)unitValueValue->actor, 0, 1, 0);
    Actor_SetHands((Actor *)unitValueValue->actor, 1, 1, 0);
    if (Chara_GetKind((Actor *)unitValueValue->actor) != 2) {
        int enable = 0;
        if (unitValueValue->kind != 22 && unitValueValue->kind != 8)
            enable = 1;
        if ((unsigned char)enable)
            Actor_SelectFace((Actor *)unitValueValue->actor, 1);
    }
}
}
