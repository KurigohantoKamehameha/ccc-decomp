#include "game/actor.h"
#include "game/item_param.h"
#include "game/chara_funcs.h"
#include "game/equip_funcs.h"
#include "game/master_funcs.h"
#include "game/skill_funcs.h"

struct Eq {
    char p[0xA];
    short a, b, c, d;
};

extern "C" {
int Master_GetEquipSkillAt(Actor *actor, int i, int kind)
{
    int r[4] = {-1, -1, -1, -1};
    int n = 0;
    if (actor->data && !Chara_GetKind(actor)) {
        Eq *e = (Eq *)actor->data;
        if (e->a != -1 && e->b != -1) {
            EquipParam *it = Equip_Find(e->a, e->b);
            if (it) {
                if (it->skill1Category != -1 && it->skill1Item != -1) {
                    if (it->skill1Category == e->c && it->skill1Item == e->d && it->skill1 != -1 &&
                        Skill_IsInScope(it->skill1, kind))
                        r[n++] = it->skill1;
                } else if (it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                    r[n++] = it->skill1;
                if (it->skill2Category != -1 && it->skill2Item != -1) {
                    if (it->skill2Category == e->c && it->skill2Item == e->d && it->skill2 != -1 &&
                        Skill_IsInScope(it->skill2, kind))
                        r[n++] = it->skill2;
                } else if (it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                    r[n++] = it->skill2;
            }
        }
        if (e->c != -1 && e->d != -1) {
            EquipParam *it = Equip_Find(e->c, e->d);
            if (it) {
                if (it->skill1Category != -1 && it->skill1Item != -1) {
                    if (it->skill1Category == e->a && it->skill1Item == e->b && it->skill1 != -1 &&
                        Skill_IsInScope(it->skill1, kind))
                        r[n++] = it->skill1;
                } else if (it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                    r[n++] = it->skill1;
                if (it->skill2Category != -1 && it->skill2Item != -1) {
                    if (it->skill2Category == e->a && it->skill2Item == e->b && it->skill2 != -1 &&
                        Skill_IsInScope(it->skill2, kind))
                        r[n++] = it->skill2;
                } else if (it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                    r[n++] = it->skill2;
            }
        }
    }
    return r[i];
}
}
