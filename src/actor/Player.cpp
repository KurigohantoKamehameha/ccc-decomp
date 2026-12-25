#include "game/actor_funcs.h"
#include "game/chara_funcs.h"
#include "game/field_status_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/master_funcs.h"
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
    int result = (int)Actor_FindByName((const char *)(&s_player));
    if (result != 0) {
        Actor_SetColorIds((Actor *)result, glassColor, legColor);
    }
    g_Save.glassColor = glassColor;
    g_Save.legColor = legColor;
}

void Player_SetAccessoryFlags(int accessoryFlags, int p1)
{
    int result = (int)Actor_FindByName((const char *)(&s_player));
    if (result != 0) {
        Actor_SetAccessoryFlags((Actor *)result, accessoryFlags, p1);
    }
    g_Save.accessoryFlags = accessoryFlags;
    g_Save.accessoryFlags2 = p1;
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
            other = Actor_FindByKind(1);
            if (other) {
                other->leader = actor;
                actor->partner = other;
            }
        }
    }
    save->playerOutfit = model;
    Var_Set(VAR_PLAYER_OUTFIT, model);
}

struct Packet {
    unsigned char a;
    int b, c, d, e, f14, f18, f1C;
    unsigned char f20;
    int f24, f28, f2C, f30, f34, f38;
    float f3C;
    int f40;

    Packet()
    {
        b = -1;
        e = -1;
        d = -1;
        c = -1;
        a = 0;
        f18 = 0;
        f14 = 0;
        f1C = 0;
        f20 = 0;
        f40 = 0;
        f38 = 0;
        f34 = 0;
        f30 = 0;
        f2C = 0;
        f28 = 0;
        f24 = 0;
        f3C = 0;
    }
};

int Player_UseItem(int category, int index)
{
    ItemParam *item = (ItemParam *)(Item_Find(category, index));
    if (item) {
        Actor_FindByKind(0);
        Packet p;
        if (FieldStatus_IsKnownType(item->effect1))
            FieldStatus_Add(-1, item->effect1, 0, 0);
        p.b = 0;
        p.c = category;
        p.d = index;
        Actor_ApplyFieldEffect((Actor *)&p);
        return 1;
    }
    return 0;
}

struct UseSkillPacket {
    unsigned char a;
    int b, c, d;
    void *skill;
    int f14, f18, f1C;
    unsigned char f20;
    int f24, f28, f2C, f30, f34, f38;
    float f3C;
    int f40;

    UseSkillPacket()
    {
        d = -1;
        c = -1;
        a = 0;
        f18 = 0;
        f14 = 0;
        f1C = 0;
        f20 = 0;
        f40 = 0;
        f38 = 0;
        f34 = 0;
        f30 = 0;
        f2C = 0;
        f28 = 0;
        f24 = 0;
        f3C = 0;
    }
};

int Player_UseSkill(void *skill, int arg)
{
    Actor_FindByKind(0);
    UseSkillPacket p;
    int one = 1;
    p.b = one;
    p.skill = skill;
    if (FieldStatus_IsKnownType(SkillData_Get12((int)(skill))))
        FieldStatus_Add((int)skill, SkillData_Get12((int)(skill)), arg, 1);
    Actor_ApplyFieldEffect((Actor *)&p);
    return one;
}

int Player_GetSkillCount(void)
{
    int r0 = (int)Actor_FindByKind(0);
    int r1 = Master_CountEquipSkills((Actor *)r0, 1);
    return r1;
}

extern "C" {
extern int func_0881F7B8(void)
{
    return 1;
}
}
