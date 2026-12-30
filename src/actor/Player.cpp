#include "game/chara_pack_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/action.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/chara_funcs.h"
#include "game/field_status_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/master_funcs.h"
#include "game/party_funcs.h"
#include "game/player_funcs.h"
#include "game/player_globals.h"
#include "game/save.h"
#include "game/skill_data_funcs.h"
#include "game/story_vars.h"
#include "game/var_funcs.h"

extern "C" {
extern const char s_player[];
}

void Player_SetCostume(int costumePart0, int costumePart1, int costumePart2)
{
    Actor *player = Actor_FindByName(s_player);
    if (player) {
        switch (player->id) {
        case 0:
            Actor_SetCostumeTextures(player, costumePart0, costumePart1);
            break;
        case 1:
            Actor_SetCostumeTextures3(player, costumePart0, costumePart1, costumePart2);
            break;
        }
    }
    g_Save.costumePart0 = costumePart0;
    g_Save.costumePart1 = costumePart1;
    g_Save.costumePart2 = costumePart2;
}

void Player_SetColors(int glassColor, int legColor)
{
    Actor *player = Actor_FindByName(s_player);
    if (player) {
        Actor_SetColorIds(player, glassColor, legColor);
    }
    g_Save.glassColor = glassColor;
    g_Save.legColor = legColor;
}

void Player_SetAccessoryFlags(int accessoryFlags, int accessoryFlags2)
{
    Actor *player = Actor_FindByName(s_player);
    if (player) {
        Actor_SetAccessoryFlags(player, accessoryFlags, accessoryFlags2);
    }
    g_Save.accessoryFlags = accessoryFlags;
    g_Save.accessoryFlags2 = accessoryFlags2;
}

extern "C" void Player_ReleaseModel(void)
{
    int id = g_Save.playerId;
    if (id != -1) {
        Actor *player = Actor_FindById(id);
        if (player) {
            Vec3W pos;
            Vec3W *current = (Vec3W *)Actor_BackupPos(player);
            if (current)
                pos = *current;
            g_SavedPlayerPos = pos;
            g_SavedPlayerYaw = Actor_GetYaw(player);
            Chara_ReleaseResources(player, 1);
            CharacterData *entry = (CharacterData *)CharaData_Find(id);
            if (entry) {
                CharaData_Free(entry);
                CharaPack_ReleaseByCharaId(id);
            }
        }
    }
}

void Player_LoadModel(int model)
{
    Save *save = &g_Save;
    int id = save->playerId;
    if (id != -1) {
        Actor *actor = Chara_LoadModel(0, 0, id, -1, -1, 1, 0, save->servantLevel, 0, model, 1, 0, 0, 0, 0);
        if (actor) {
            Actor *other;
            Actor_SetPosVec(actor, ((char *)&g_SavedPlayerPos));
            Actor_SetRotY(actor, g_SavedPlayerYaw);
            other = Actor_FindByKind(ACTOR_KIND_SERVANT);
            if (other) {
                other->leader = actor;
                actor->partner = other;
            }
        }
    }
    save->playerOutfit = model;
    Var_Set(VAR_PLAYER_OUTFIT, model);
}

int Player_UseItem(int category, int index)
{
    ItemParam *item = (ItemParam *)Item_Find(category, index);
    if (item) {
        Actor_FindByKind(ACTOR_KIND_PLAYER);
        EmptyAction action;
        if (FieldStatus_IsKnownType(item->effect1))
            FieldStatus_Add(-1, item->effect1, 0, 0);
        action.source.kind = ACTION_SOURCE_ITEM;
        action.source.category = category;
        action.source.item = index;
        Actor_ApplyFieldEffect(&action);
        return 1;
    }
    return 0;
}

int Player_UseSkill(void *skill, int arg)
{
    Actor_FindByKind(ACTOR_KIND_PLAYER);
    EmptyAction action;
    int one = 1;
    action.source.kind = one;
    action.source.skill = (int)skill;
    if (FieldStatus_IsKnownType(SkillData_Get12((int)skill)))
        FieldStatus_Add((int)skill, SkillData_Get12((int)skill), arg, 1);
    Actor_ApplyFieldEffect(&action);
    return one;
}

int Player_GetSkillCount(void)
{
    return Master_CountEquipSkills(Actor_FindByKind(ACTOR_KIND_PLAYER), 1);
}

extern "C" {
int Actor_OnLoadedStub(void)
{
    return 1;
}
}

inline int Dead(Actor *actor)
{
    return actor->flags & ACTOR_DEFEATED;
}

int Party_IsDown(void)
{
    Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (actor && Dead(actor))
        return 1;
    actor = Actor_FindByKind(ACTOR_KIND_SERVANT);
    if (actor && (Dead(actor) || Chara_GetHp(actor) <= 0))
        return 1;
    return 0;
}
