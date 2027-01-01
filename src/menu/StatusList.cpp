#include "game/addr.h"
#include "game/game_flags.h"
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
    Addr fixedPool = (Addr)FixedPool_New(0x20, 0xB);
    g_StatusPool = fixedPool;
    DList_Init(&g_StatusList);
}

void StatusList_Destroy(void)
{
    if (g_StatusPool == 0) {
        return;
    }
    DList_Init(&g_StatusList);
    FixedPool_Delete((void *)AS_POINTER(g_StatusPool));
    g_StatusPool = 0;
}

void StatusList_Remove(Addr status)
{
    DList_Remove((DListNode *)(status + 20));
    FixedPool_Return((char *)AS_POINTER(g_StatusPool), (FileTask *)status);
}

void StatusList_RemoveByKey(int kind)
{
    if (g_StatusPool == 0)
        return;
    for (DListNode *node = g_StatusList.next; node != &g_StatusList;) {
        FieldStatus *status = (FieldStatus *)node->data;
        node = node->next;
        if (status->kind == kind)
            StatusList_Remove((Addr)status);
    }
}

FieldStatus *StatusList_Add(Addr charaMsg, int id, Addr count, int flags)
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
        fieldStatus = (FieldStatus *)FixedPool_Take((void *)AS_POINTER(g_StatusPool));
        if (fieldStatus) {
            DList_Init(&fieldStatus->node);
            fieldStatus->node.data = fieldStatus;
            DList_InsertBefore(&g_StatusList, &fieldStatus->node);
        }
    }
    if (fieldStatus) {
        fieldStatus->kind = id;
        fieldStatus->flags = flags;
        fieldStatus->count = count;
        fieldStatus->timer = 0;
        fieldStatus->charaMsg = charaMsg;
    }
    return fieldStatus;
}

int StatusList_GetFlags(void)
{
    int flags = 0;
    if (g_GameState.flags & GAME_DUNGEON) {
        Actor *master = Actor_GetAt(0);
        if (g_StatusPool) {
            for (DListNode *node = g_StatusList.next; node != &g_StatusList;) {
                FieldStatus *status = (FieldStatus *)node->data;
                node = node->next;
                flags |= status->flags;
            }
        }
        if (master) {
            for (int i = 0; i < 2; i++) {
                switch (SkillData_Get12(Master_GetEquipSkill(master, i, 2))) {
                case 0x6A:
                    flags |= 0x40;
                    break;
                case 0x6B:
                    flags |= 0x80;
                    break;
                case 0x6C:
                    flags |= 0x100;
                    break;
                }
            }
        }
    }
    return flags;
}

inline void Se(int id, bool f = false)
{
    Sound_PlaySeIndex(g_Sound, id, f, 0, 0x7F, 0x40);
}

inline void DamageServant(int damage, int color)
{
    Actor *actor = Actor_FindByKind(ACTOR_KIND_SERVANT);
    if (actor) {
        Chara_AddHp(actor, -damage);
        if (Chara_GetHp(actor) <= 0)
            Chara_SetHp(actor, 1);
        Chara_AddMp(actor, -damage);
        Actor_StartTint(actor, 2, color, 0xFF969696, 0x18);
    }
}

inline void DamagePlayerMp(Actor *actor, int damage, int color)
{
    Chara_AddMp(actor, -damage);
    Vec3WA position = actor->position;
    position.y += 0.35;
    DungeonDamage_Show(&actor->position, -damage, -1, 0, 0);
    Se(0x50);
    Actor_StartTint(actor, 2, color, 0xFF969696, 0x18);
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
                int damage = 0;
                int color = 0;
                Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (fieldStatus->kind == 3) {
                    float *rate = (float *)BgField_GetPoisonRate();
                    if (rate) {
                        if (actor) {
                            damage = (int)((float)Chara_GetMaxMp(actor) * (*rate / 100.0f));
                            color = 0xFF2020FF;
                            DamagePlayerMp(actor, damage, color);
                        }
                        DamageServant(damage, color);
                        fieldStatus->timer = 0;
                        break;
                    }
                } else if (fieldStatus->kind == 111) {
                    damage = 1;
                    color = 0xFF2020FF;
                } else if (fieldStatus->kind == 110) {
                    damage = 1;
                    color = 0xFFFFFF20;
                } else if (fieldStatus->kind == 112) {
                    damage = 10;
                    color = 0xFF2020FF;
                }
                if (actor)
                    DamagePlayerMp(actor, damage, color);
                DamageServant(damage, color);
                fieldStatus->timer = 0;
            }
            if (fieldStatus->count != -1 && --fieldStatus->count <= 0) {
                FieldTrap_ClearPoisonOn();
                StatusList_Remove((Addr)fieldStatus);
            }
            break;
        case 4:
            if (++fieldStatus->timer == 120) {
                Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (actor) {
                    int effect = 0x22C3000;
                    Se(0x210);
                    Vec3WA *position = &actor->position;
                    FieldEffect_SpawnAt(effect, position);
                    FieldEffect_SpawnAt(0x200005A, position);
                    actor->safeTime = 0x3C;
                    actor->stateFlags |= ACTOR_STATE_HAS_REACTION;
                    actor->reactions |= 0x400;
                    fieldStatus->timer = 0;
                }
            }
            if (fieldStatus->count != -1 && --fieldStatus->count <= 0) {
                FieldTrap_ClearStunOn();
                StatusList_Remove((Addr)fieldStatus);
            }
            break;
        default:
            if (fieldStatus->count != -1 && --fieldStatus->count <= 0) {
                Se(0x6D);
                DungeonHud_PushCharaMsg(fieldStatus->charaMsg);
                StatusList_Remove((Addr)fieldStatus);
            }
            break;
        }
    }
}
