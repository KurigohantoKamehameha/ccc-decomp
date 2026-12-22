extern "C" {
#include "game/battle.h"
#include "game/actor.h"

void Actor_ShowWeapon(Actor *, int, int);
void Actor_SetHands(Actor *, int, int, int);
void func_0880AFA0(Actor *, int);
int Chara_GetKind(Actor *);

void func_088448AC(BattleUnit *unit)
{
    BattleUnit *unitValue = unit;
    BattleUnit *unitValueValue = unitValue;
    int q_kind = unitValue->kind;
    if (q_kind == 18) {
        Actor_ShowWeapon(((Actor *)unitValue->id), 0, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 2, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 3, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 4, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 5, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 6, 0);
    } else if (q_kind == 20) {
        Actor_ShowWeapon(((Actor *)unitValue->id), 0, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 1, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 2, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 3, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 4, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 5, 0);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 6, 0);
    } else if (q_kind == 41) {
        Actor_ShowWeapon(((Actor *)unitValue->id), 2, 0);
    } else if (q_kind == 22) {
        Actor_ShowWeapon(((Actor *)unitValue->id), 0, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 2, 0);
    } else if (Chara_GetKind(((Actor *)unitValue->id)) == 1) {
        Actor_ShowWeapon((Actor *)unitValueValue->id, 0, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 1, 1);
        Actor_ShowWeapon((Actor *)unitValueValue->id, 2, 1);
    }
    Actor_SetHands((Actor *)unitValueValue->id, 0, 1, 0);
    Actor_SetHands((Actor *)unitValueValue->id, 1, 1, 0);
    if (Chara_GetKind((Actor *)unitValueValue->id) != 2) {
        int enable = 0;
        if (unitValueValue->kind != 22 && unitValueValue->kind != 8)
            enable = 1;
        if ((unsigned char)enable)
            func_0880AFA0((Actor *)unitValueValue->id, 1);
    }
}
}
