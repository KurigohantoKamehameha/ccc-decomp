#include "game/actor_flags.h"
#include "game/actor_kinds.h"
#include "game/status_list.h"
#include "game/actor_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/chara_funcs.h"
#include "game/d_list_funcs.h"
#include "game/dungeon_damage_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/field_trap_funcs.h"
#include "game/fixed_pool_funcs.h"
#include "game/master_funcs.h"
#include "game/save.h"
#include "game/skill_data_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/status_list_funcs.h"
#include "game/status_list_globals.h"
#include "game/status_menu_globals.h"
#include "game/vec.h"
#include "game/field_effect_funcs.h"

void StatusList_Create(void)
{
    if (g_StatusPool != 0) {
        return;
    }
    int r0 = (int)FixedPool_New(0x20, 0xB);
    g_StatusPool = r0;
    DList_Init((DListNode *)(&g_StatusList));
}

void StatusList_Destroy(void)
{
    if (g_StatusPool == 0) {
        return;
    }
    DList_Init((DListNode *)(&g_StatusList));
    FixedPool_Delete((void *)g_StatusPool);
    g_StatusPool = 0;
}

void StatusList_Remove(int p0)
{
    DList_Remove((DListNode *)(p0 + 20));
    FixedPool_Return((char *)g_StatusPool, (FileTask *)p0);
}

void StatusList_RemoveByKey(int arg0)
{
    int *temp_a0;
    void *var_s1;

    if (g_StatusPool != 0) {
        var_s1 = (*(void **)((char *)(&g_StatusList) + 4));
        if (var_s1 != &g_StatusList) {
            do {
                temp_a0 = (*(int **)((char *)var_s1 + 0));
                var_s1 = (*(void **)((char *)var_s1 + 4));
                if (*temp_a0 == arg0) {
                    StatusList_Remove((int)temp_a0);
                }
            } while (var_s1 != &g_StatusList);
        }
    }
}

FieldStatus *StatusList_Add(int a, int id, int c, int d)
{
    FieldStatus *fieldStatus = 0;
    DListNode *node;
    for (node = g_StatusList.next; node != &g_StatusList; node = node->next) {
        if (!node)
            break;
        if (((FieldStatus *)node->data)->kind == id) {
            fieldStatus = (FieldStatus *)node->data;
            break;
        }
    }
    if (!fieldStatus) {
        fieldStatus = (FieldStatus *)FixedPool_Take((void *)g_StatusPool);
        if (fieldStatus) {
            DList_Init(&fieldStatus->node);
            fieldStatus->node.data = fieldStatus;
            DList_InsertBefore(&g_StatusList, &fieldStatus->node);
        }
    }
    if (fieldStatus) {
        fieldStatus->kind = id;
        fieldStatus->flags = d;
        fieldStatus->count = c;
        fieldStatus->timer = 0;
        fieldStatus->charaMsg = a;
    }
    return fieldStatus;
}

inline void *inline_fn()
{
    return *((void **)(((signed char *)(&g_StatusList)) + 4));
}

int StatusList_GetFlags(void)
{
    int temp_s0;
    int temp_v0;
    int var_s1;
    int var_s2;
    void *temp_a2;
    void *var_a0;
    var_s1 = 0;
    if ((*((int *)(((signed char *)(&g_GameState)) + 4))) & 0x40) {
        temp_s0 = (int)Actor_GetAt(0);
        if (g_StatusPool != 0) {
            var_a0 = inline_fn();
            if (var_a0 != (&g_StatusList)) {
                do {
                    temp_a2 = *((void **)(((signed char *)var_a0) + 0));
                    var_a0 = *((void **)(((signed char *)var_a0) + 4));
                    var_s1 |= *((int *)(((signed char *)temp_a2) + 0xC));
                } while (var_a0 != (&g_StatusList));
            }
        }
        var_s2 = 0;
        if (temp_s0 != 0) {
            do {
                temp_v0 = SkillData_Get12(Master_GetEquipSkill((Actor *)temp_s0, var_s2, 2));
                switch (temp_v0) {
                    // The dead checks in this switch are needed for the match
                    if (1) {
                    case 0x6A:
                        var_s1 |= 0x40;
                        break;

                        if (var_s2) {
                        }
                    case 0x6C:
                        var_s1 |= 0x100;
                        break;
                    }
                case 0x6B:
                    var_s1 |= 0x80;
                    break;
                }

                var_s2 += 1;
            } while (var_s2 < 2);
        }
    }
    return var_s1;
}

inline void Se(int id, bool f = false)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, f, 0, 0x7F, 0x40);
}

inline void HitB(int dmg, int col)
{
    Actor *actor = Actor_FindByKind(ACTOR_KIND_SERVANT);
    if (actor) {
        Chara_AddHp(actor, -dmg);
        if (Chara_GetHp(actor) <= 0)
            Chara_SetHp(actor, 1);
        Chara_AddMp(actor, -dmg);
        Actor_StartTint(actor, 2, col, 0xFF969696, 0x18);
    }
}

inline void HitA(Actor *actor, int dmg, int col)
{
    Chara_AddMp(actor, -dmg);
    Vec3WA p = actor->position;
    p.y += 0.35;
    DungeonDamage_Show(&actor->position, -dmg, -1, 0, 0);
    Se(0x50);
    Actor_StartTint(actor, 2, col, 0xFF969696, 0x18);
}

void StatusList_Update(void)
{
    if (!g_StatusPool)
        return;
    DListNode *next;
    for (DListNode *it = g_StatusList.next; it != &g_StatusList; it = next) {
        FieldStatus *fieldStatus = (FieldStatus *)it->data;
        next = it->next;
        switch (fieldStatus->kind) {
        case 3:
        case 110:
        case 111:
        case 112:
            if (++fieldStatus->timer == 120) {
                int dmg = 0;
                int col = 0;
                Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (fieldStatus->kind == 3) {
                    float *x = (float *)BgField_GetPoisonRate();
                    if (x) {
                        if (actor) {
                            dmg = (int)((float)Chara_GetMaxMp(actor) * (*x / 100.0f));
                            col = 0xFF2020FF;
                            HitA(actor, dmg, col);
                        }
                        HitB(dmg, col);
                        fieldStatus->timer = 0;
                        break;
                    }
                } else if (fieldStatus->kind == 111) {
                    dmg = 1;
                    col = 0xFF2020FF;
                } else if (fieldStatus->kind == 110) {
                    dmg = 1;
                    col = 0xFFFFFF20;
                } else if (fieldStatus->kind == 112) {
                    dmg = 10;
                    col = 0xFF2020FF;
                }
                if (actor)
                    HitA(actor, dmg, col);
                HitB(dmg, col);
                fieldStatus->timer = 0;
            }
            if (fieldStatus->count != -1 && --fieldStatus->count <= 0) {
                FieldTrap_ClearPoisonOn();
                StatusList_Remove((int)fieldStatus);
            }
            break;
        case 4:
            if (++fieldStatus->timer == 120) {
                Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (actor) {
                    int id = 0x22C3000;
                    Se(0x210);
                    Vec3WA *position = &actor->position;
                    FieldEffect_SpawnAt(id, position);
                    FieldEffect_SpawnAt(0x200005A, position);
                    actor->safeTime = 0x3C;
                    actor->stateFlags |= ACTOR_STATE_HAS_REACTION;
                    actor->reactions |= 0x400;
                    fieldStatus->timer = 0;
                }
            }
            if (fieldStatus->count != -1 && --fieldStatus->count <= 0) {
                FieldTrap_ClearStanOn();
                StatusList_Remove((int)fieldStatus);
            }
            break;
        default:
            if (fieldStatus->count != -1 && --fieldStatus->count <= 0) {
                Se(0x6D);
                DungeonHud_PushCharaMsg(fieldStatus->charaMsg);
                StatusList_Remove((int)fieldStatus);
            }
            break;
        }
    }
}
