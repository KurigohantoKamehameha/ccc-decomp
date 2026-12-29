#include "game/actor.h"
#include "game/chara_funcs.h"
#include "game/equip_funcs.h"
#include "game/item_param.h"
#include "game/master_funcs.h"
#include "game/skill_funcs.h"

void Master_GetEquipMpEffects(Actor *actor, int *arg1, int *arg2, int arg3)
{
    short temp_a0;
    short temp_a0_2;
    short temp_a1;
    short temp_s2_2;
    void *temp_s2;

    *arg1 = 0;
    *arg2 = 0;
    if (Chara_GetKind(actor) == 0) {
        temp_s2 = actor->data;
        temp_a0 = (*(short *)((char *)temp_s2 + 0xA));
        if (temp_a0 != -1) {
            temp_a1 = (*(short *)((char *)temp_s2 + 0xC));
            if (temp_a1 != -1) {
                *arg1 = (*(int *)((char *)(Equip_Find(temp_a0, temp_a1)) + 0x48));
            }
        }
        temp_a0_2 = (*(short *)((char *)temp_s2 + 0xE));
        if (temp_a0_2 != -1) {
            temp_s2_2 = (*(short *)((char *)temp_s2 + 0x10));
            if (temp_s2_2 != -1) {
                *arg2 = (*(int *)((char *)(Equip_Find(temp_a0_2, temp_s2_2)) + 0x48));
            }
        }
    }
}

int Master_ScaleMpCost(int value, Actor *actor)
{
    if (Chara_GetKind(actor) == 0) {
        int first = 0;
        int second = 0;
        Master_GetEquipMpEffects(actor, &first, &second, 0);
        if (!first) {
            if (!second)
                return value;
        }
        if (first == 2 || second == 2) {
            value = 1;
        } else if (first == 1 || second == 1) {
            value = (int)(value * 0.5f);
        } else if (first == 4 || second == 4) {
            value = (int)(value * 2.0f);
        }
    }
    return value;
}

typedef struct Param {
    char pad[0xA];
    short a, b, c, d;
} Param;

void Master_SetEquip(Actor *actor, int slot, int a, int b, unsigned char keep)
{
    if (actor->data && !Chara_GetKind(actor)) {
        Param *param = (Param *)actor->data;
        if (!slot) {
            param->a = a;
            param->b = b;
        } else if (slot == 1) {
            param->c = a;
            param->d = b;
        }
        Chara_RecalcMaxMp(actor, keep);
        if (keep) {
            int max = Chara_GetMaxMp(actor);
            if (max < Chara_GetMp(actor))
                Chara_SetMp(actor, Chara_GetMaxMp(actor));
        } else
            Chara_SetMp(actor, Chara_GetMaxMp(actor));
    }
}

void Master_ClearEquip(int p0, int slot, int p2)
{
    Master_SetEquip((Actor *)p0, slot, -1, -1, (p2 & 0xFF));
}

int Master_CountEquipSkills(Actor *actor, int kind)
{
    int r[4] = {-1, -1, -1, -1};
    int i, n = 0;
    for (i = 0; i < 4; i++) {
        r[i] = Master_GetEquipSkillAt(actor, i, kind);
        if (r[i] != -1)
            n++;
    }
    return n;
}

int Master_GetEquipSkill(Actor *actor, int n, int kind)
{
    int found[4] = {-1, -1, -1, -1};
    int seen = 0, i;
    for (i = 0; i < 4; i++) {
        found[i] = Master_GetEquipSkillAt(actor, i, kind);
        if (found[i] != -1) {
            if (n == seen)
                return found[i];
            seen++;
        }
    }
    return -1;
}

struct Eq {
    char p[0xA];
    short a, b, c, d;
};

int Master_GetEquipSkillAt(Actor *actor, int i, int kind)
{
    int r[4] = {-1, -1, -1, -1};
    int n = 0;
    if (actor->data && !Chara_GetKind(actor)) {
        Eq *data = (Eq *)actor->data;
        if (data->a != -1 && data->b != -1) {
            EquipParam *it = Equip_Find(data->a, data->b);
            if (it) {
                if (it->skill1Category != -1 && it->skill1Item != -1) {
                    if (it->skill1Category == data->c && it->skill1Item == data->d && it->skill1 != -1 &&
                        Skill_IsInScope(it->skill1, kind))
                        r[n++] = it->skill1;
                } else if (it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                    r[n++] = it->skill1;
                if (it->skill2Category != -1 && it->skill2Item != -1) {
                    if (it->skill2Category == data->c && it->skill2Item == data->d && it->skill2 != -1 &&
                        Skill_IsInScope(it->skill2, kind))
                        r[n++] = it->skill2;
                } else if (it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                    r[n++] = it->skill2;
            }
        }
        if (data->c != -1 && data->d != -1) {
            EquipParam *it = Equip_Find(data->c, data->d);
            if (it) {
                if (it->skill1Category != -1 && it->skill1Item != -1) {
                    if (it->skill1Category == data->a && it->skill1Item == data->b && it->skill1 != -1 &&
                        Skill_IsInScope(it->skill1, kind))
                        r[n++] = it->skill1;
                } else if (it->skill1 != -1 && Skill_IsInScope(it->skill1, kind))
                    r[n++] = it->skill1;
                if (it->skill2Category != -1 && it->skill2Item != -1) {
                    if (it->skill2Category == data->a && it->skill2Item == data->b && it->skill2 != -1 &&
                        Skill_IsInScope(it->skill2, kind))
                        r[n++] = it->skill2;
                } else if (it->skill2 != -1 && Skill_IsInScope(it->skill2, kind))
                    r[n++] = it->skill2;
            }
        }
    }
    return r[i];
}
