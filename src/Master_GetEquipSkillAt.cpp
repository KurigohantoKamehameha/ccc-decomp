#include "game/actor.h"

struct Item { char p[0x28]; int skill1, a1, b1, skill2, a2, b2; };
struct Eq { char p[0xA]; short a, b, c, d; };

extern "C" {
int Chara_GetKind(Actor *);
Item *Equip_Find(int, int);
int Skill_IsInScope(int, int);
int Master_GetEquipSkillAt(Actor *actor, int i, int kind)
{
    int r[4] = { -1, -1, -1, -1 };
    int n = 0;
    if (actor->data && !Chara_GetKind(actor)) {
        Eq *e = (Eq *)actor->data;
        if (e->a != -1 && e->b != -1) {
            Item *it = Equip_Find(e->a, e->b);
            if (it) {
                if (it->a1 != -1 && it->b1 != -1) {
                    if (it->a1 == e->c && it->b1 == e->d && it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                        r[n++] = it->skill1;
                } else if (it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                    r[n++] = it->skill1;
                if (it->a2 != -1 && it->b2 != -1) {
                    if (it->a2 == e->c && it->b2 == e->d && it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                        r[n++] = it->skill2;
                } else if (it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                    r[n++] = it->skill2;
            }
        }
        if (e->c != -1 && e->d != -1) {
            Item *it = Equip_Find(e->c, e->d);
            if (it) {
                if (it->a1 != -1 && it->b1 != -1) {
                    if (it->a1 == e->a && it->b1 == e->b && it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                        r[n++] = it->skill1;
                } else if (it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                    r[n++] = it->skill1;
                if (it->a2 != -1 && it->b2 != -1) {
                    if (it->a2 == e->a && it->b2 == e->b && it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                        r[n++] = it->skill2;
                } else if (it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                    r[n++] = it->skill2;
            }
        }
    }
    return r[i];
}
}
