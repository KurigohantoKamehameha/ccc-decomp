#include "game/addr.h"
#include "game/actor.h"
#include "game/actor_params.h"
#include "game/chara_funcs.h"
#include "game/equip_funcs.h"
#include "game/item_param.h"
#include "game/master_funcs.h"
#include "game/skill_funcs.h"

// EquipParam::mpEffect
enum MpEffect {
    MP_COST_HALF = 1,
    MP_COST_ONE = 2,
    MP_COST_DOUBLE = 4
};

void Master_GetEquipMpEffects(Actor *actor, int *first, int *second, int)
{
    *first = 0;
    *second = 0;
    if (Chara_GetKind(actor) == 0) {
        MasterParam *param = (MasterParam *)actor->data;
        if (param->equips[0].category != -1 && param->equips[0].id != -1)
            *first = Equip_Find(param->equips[0].category, param->equips[0].id)->mpEffect;
        if (param->equips[1].category != -1 && param->equips[1].id != -1)
            *second = Equip_Find(param->equips[1].category, param->equips[1].id)->mpEffect;
    }
}

int Master_ScaleMpCost(int cost, Actor *actor)
{
    if (Chara_GetKind(actor) == 0) {
        int first = 0;
        int second = 0;
        Master_GetEquipMpEffects(actor, &first, &second, 0);
        if (!first) {
            if (!second)
                return cost;
        }
        if (first == MP_COST_ONE || second == MP_COST_ONE) {
            cost = 1;
        } else if (first == MP_COST_HALF || second == MP_COST_HALF) {
            cost = (int)(cost * 0.5f);
        } else if (first == MP_COST_DOUBLE || second == MP_COST_DOUBLE) {
            cost = (int)(cost * 2.0f);
        }
    }
    return cost;
}

void Master_SetEquip(Actor *actor, int slot, int category, int id, unsigned char keepMp)
{
    if (actor->data && !Chara_GetKind(actor)) {
        MasterParam *param = (MasterParam *)actor->data;
        if (slot == 0) {
            param->equips[0].category = category;
            param->equips[0].id = id;
        } else if (slot == 1) {
            param->equips[1].category = category;
            param->equips[1].id = id;
        }
        Chara_RecalcMaxMp(actor, keepMp);
        if (keepMp) {
            int max = Chara_GetMaxMp(actor);
            if (max < Chara_GetMp(actor))
                Chara_SetMp(actor, Chara_GetMaxMp(actor));
        } else {
            Chara_SetMp(actor, Chara_GetMaxMp(actor));
        }
    }
}

void Master_ClearEquip(Actor *actor, int slot, unsigned char keepMp)
{
    Master_SetEquip(actor, slot, -1, -1, keepMp);
}

int Master_CountEquipSkills(Actor *actor, int scope)
{
    int skills[4] = {-1, -1, -1, -1};
    int i, count = 0;
    for (i = 0; i < 4; i++) {
        skills[i] = Master_GetEquipSkillAt(actor, i, scope);
        if (skills[i] != -1)
            count++;
    }
    return count;
}

Addr Master_GetEquipSkill(Actor *actor, int index, int scope)
{
    int skills[4] = {-1, -1, -1, -1};
    int seen = 0, i;
    for (i = 0; i < 4; i++) {
        skills[i] = Master_GetEquipSkillAt(actor, i, scope);
        if (skills[i] != -1) {
            if (index == seen)
                return skills[i];
            seen++;
        }
    }
    return -1;
}

int Master_GetEquipSkillAt(Actor *actor, int index, int scope)
{
    int skills[4] = {-1, -1, -1, -1};
    int count = 0;
    if (actor->data && !Chara_GetKind(actor)) {
        MasterParam *param = (MasterParam *)actor->data;
        if (param->equips[0].category != -1 && param->equips[0].id != -1) {
            EquipParam *equip = Equip_Find(param->equips[0].category, param->equips[0].id);
            if (equip) {
                if (equip->skill1Category != -1 && equip->skill1Item != -1) {
                    if (equip->skill1Category == param->equips[1].category &&
                        equip->skill1Item == param->equips[1].id && equip->skill1 != -1 &&
                        Skill_IsInScope(equip->skill1, scope))
                        skills[count++] = equip->skill1;
                } else if (equip->skill1 != -1 && Skill_IsInScope(equip->skill1, scope))
                    skills[count++] = equip->skill1;
                if (equip->skill2Category != -1 && equip->skill2Item != -1) {
                    if (equip->skill2Category == param->equips[1].category &&
                        equip->skill2Item == param->equips[1].id && equip->skill2 != -1 &&
                        Skill_IsInScope(equip->skill2, scope))
                        skills[count++] = equip->skill2;
                } else if (equip->skill2 != -1 && Skill_IsInScope(equip->skill2, scope))
                    skills[count++] = equip->skill2;
            }
        }
        if (param->equips[1].category != -1 && param->equips[1].id != -1) {
            EquipParam *equip = Equip_Find(param->equips[1].category, param->equips[1].id);
            if (equip) {
                if (equip->skill1Category != -1 && equip->skill1Item != -1) {
                    if (equip->skill1Category == param->equips[0].category &&
                        equip->skill1Item == param->equips[0].id && equip->skill1 != -1 &&
                        Skill_IsInScope(equip->skill1, scope))
                        skills[count++] = equip->skill1;
                } else if (equip->skill1 != -1 && Skill_IsInScope(equip->skill1, scope))
                    skills[count++] = equip->skill1;
                if (equip->skill2Category != -1 && equip->skill2Item != -1) {
                    if (equip->skill2Category == param->equips[0].category &&
                        equip->skill2Item == param->equips[0].id && equip->skill2 != -1 &&
                        Skill_IsInScope(equip->skill2, scope))
                        skills[count++] = equip->skill2;
                } else if (equip->skill2 != -1 && Skill_IsInScope(equip->skill2, scope))
                    skills[count++] = equip->skill2;
            }
        }
    }
    return skills[index];
}
