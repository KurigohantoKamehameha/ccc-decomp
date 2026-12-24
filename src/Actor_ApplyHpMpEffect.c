#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_funcs.h"

int Chara_GetMp(Actor *);
int Chara_GetHp(Actor *);
void Chara_AddMp(Actor *, int);
void Chara_AddHp(Actor *, int);

int Actor_ApplyHpMpEffect(Actor *actor, int kind, int amount, int parameter)
{
    int change = 0;
    switch (kind) {
    case 0:
    case 1:
        if (CharaId_Kind(actor->charaId) == 0) {
            int current = Chara_GetMp(actor);
            int maximum = Chara_GetMaxMp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddMp(actor, change);
        } else {
            int current = Chara_GetHp(actor);
            int maximum = Chara_GetMaxHp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddHp(actor, change);
        }
        break;
    case 13:
    case 29:
        if (CharaId_Kind(actor->charaId) == 0) {
            int current = Chara_GetMp(actor);
            int maximum = Chara_GetMaxMp(actor);
            change = (int)(0u - Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum));
            Chara_AddMp(actor, change);
        } else {
            int current = Chara_GetHp(actor);
            int maximum = Chara_GetMaxHp(actor);
            change = (int)(0u - Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum));
            Chara_AddHp(actor, change);
        }
        break;
    case 2:
    case 3:
        {
            int current = Chara_GetMp(actor);
            int maximum = Chara_GetMaxMp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddMp(actor, change);
        }
        break;
    case 4:
    case 5:
        if (CharaId_Kind(actor->charaId) != 0) {
            int current = Chara_GetHp(actor);
            int maximum = Chara_GetMaxHp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddHp(actor, change);
        }
        {
            int current = Chara_GetMp(actor);
            int maximum = Chara_GetMaxMp(actor);
            change = Actor_GetHpMpChange(actor, kind, parameter, amount, current, maximum);
            Chara_AddMp(actor, change);
        }
        break;
    }
    return change;
}
