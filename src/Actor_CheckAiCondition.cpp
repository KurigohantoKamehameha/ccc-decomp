#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/vec_ops.h"
#include "game/bg_field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/field_funcs.h"
#include "game/flag_funcs.h"
#include "game/dungeon_hud_funcs.h"
#include "game/area_funcs.h"
#include "game/day_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/chara_funcs.h"
#include "game/ai_conditions.h"
#include "game/chara_ids.h"
#include "game/story_vars.h"

using namespace vec_ops;

extern "C" {
extern const char s_hunt_e[1], s_mll[1];
int Var_Get(int);
}

inline Actor *Foe(Actor *s)
{
    return Actor_FindByKind((s->group ^ 1) * 2);
}

int Actor_CheckAiCondition(Actor *actor, int op, int id)
{
    switch (op) {
    case AICOND_AUTO_WINS_GT:
        if (actor->autoWinCount > id)
            return 1;
        break;
    case AICOND_AUTO_WINS_LT:
        if (actor->autoWinCount < id)
            return 1;
        break;
    case AICOND_AUTO_WINS_GE:
        if (actor->autoWinCount >= id)
            return 1;
        break;
    case AICOND_AUTO_WINS_LE:
        if (actor->autoWinCount <= id)
            return 1;
        break;
    case AICOND_AUTO_WINS_EQ:
        if (actor->autoWinCount == id)
            return 1;
        break;
    case AICOND_TREASURES_GT:
        if (actor->treasureCount > id)
            return 1;
        break;
    case AICOND_TREASURES_LT:
        if (actor->treasureCount < id)
            return 1;
        break;
    case AICOND_TREASURES_GE:
        if (actor->treasureCount >= id)
            return 1;
        break;
    case AICOND_TREASURES_LE:
        if (actor->treasureCount <= id)
            return 1;
        break;
    case AICOND_TREASURES_EQ:
        if (actor->treasureCount == id)
            return 1;
        break;
    case AICOND_AI_VALUE_GT:
        if (g_GameState.aiValue > id)
            return 1;
        break;
    case AICOND_AI_VALUE_LT:
        if (g_GameState.aiValue < id)
            return 1;
        break;
    case AICOND_AI_VALUE_GE:
        if (g_GameState.aiValue >= id)
            return 1;
        break;
    case AICOND_AI_VALUE_LE:
        if (g_GameState.aiValue <= id)
            return 1;
        break;
    case AICOND_AI_VALUE_EQ:
        if (g_GameState.aiValue == id)
            return 1;
        break;
    case AICOND_HP_GT:
        if (Chara_GetHpPercent(actor) > id)
            return 1;
        break;
    case AICOND_HP_LT:
        if (Chara_GetHpPercent(actor) < id)
            return 1;
        break;
    case AICOND_HP_GE:
        if (Chara_GetHpPercent(actor) >= id)
            return 1;
        break;
    case AICOND_HP_LE:
        if (Chara_GetHpPercent(actor) <= id)
            return 1;
        break;
    case AICOND_HP_EQ:
        if (Chara_GetHpPercent(actor) == id)
            return 1;
        break;
    case AICOND_MP_GT:
        if (Chara_GetMpPercent(actor) > id)
            return 1;
        break;
    case AICOND_MP_LT:
        if (Chara_GetMpPercent(actor) < id)
            return 1;
        break;
    case AICOND_MP_GE:
        if (Chara_GetMpPercent(actor) >= id)
            return 1;
        break;
    case AICOND_MP_LE:
        if (Chara_GetMpPercent(actor) <= id)
            return 1;
        break;
    case AICOND_MP_EQ:
        if (Chara_GetMpPercent(actor) == id)
            return 1;
        break;
    case AICOND_PARTNER_HP_GT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) > id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_LT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) < id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_GE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) >= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_LE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) <= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_HP_EQ: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) == id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_GT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) > id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_LT: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) < id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_GE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) >= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_LE: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) <= id)
            return 1;
        break;
    }
    case AICOND_PARTNER_MP_EQ: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) == id)
            return 1;
        break;
    }
    case AICOND_ENEMIES_GT:
        if (ActorMgr_CountEnemies() > id)
            return 1;
        break;
    case AICOND_ENEMIES_LT:
        if (ActorMgr_CountEnemies() < id)
            return 1;
        break;
    case AICOND_ENEMIES_GE:
        if (ActorMgr_CountEnemies() >= id)
            return 1;
        break;
    case AICOND_ENEMIES_LE:
        if (ActorMgr_CountEnemies() <= id)
            return 1;
        break;
    case AICOND_ENEMIES_EQ:
        if (ActorMgr_CountEnemies() == id)
            return 1;
        break;
    case AICOND_OBJECTS_GT:
        if (FieldObj_CountByFlags(0x1000, 0x10020) > id)
            return 1;
        break;
    case AICOND_OBJECTS_LT:
        if (FieldObj_CountByFlags(0x1000, 0x10020) < id)
            return 1;
        break;
    case AICOND_OBJECTS_GE:
        if (FieldObj_CountByFlags(0x1000, 0x10020) >= id)
            return 1;
        break;
    case AICOND_OBJECTS_LE:
        if (FieldObj_CountByFlags(0x1000, 0x10020) <= id)
            return 1;
        break;
    case AICOND_OBJECTS_EQ:
        if (FieldObj_CountByFlags(0x1000, 0x10020) == id)
            return 1;
        break;
    case AICOND_FLAG_ON:
        if (Flag_Get(id))
            return 1;
        break;
    case AICOND_FLAG_OFF:
        if (!Flag_Get(id))
            return 1;
        break;
    case AICOND_FOE_DISTANCE_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        int c = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &other->position, &actor->position);
        if (c == -1 || c < 4) {
            Vec3WA d;
            Vec3WA u;
            Sub(u, other->position, actor->position);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) >= id)
                return 1;
        } else if (c * 4 >= id)
            return 1;
        break;
    }
    case AICOND_FOE_DISTANCE_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        int c = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &other->position, &actor->position);
        if (c == -1 || c < 4) {
            Vec3WA d;
            Vec3WA u;
            Sub(u, other->position, actor->position);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= id)
                return 1;
        } else if (c * 4 <= id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_GT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount > id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_LT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount < id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount >= id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount <= id)
            return 1;
        break;
    }
    case AICOND_AUTO_WIN_LEAD_EQ: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount == id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_GT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount > id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_LT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount < id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_GE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount >= id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_LE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount <= id)
            return 1;
        break;
    }
    case AICOND_TREASURE_LEAD_EQ: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount == id)
            return 1;
        break;
    }
    case AICOND_NEAREST_ENEMY_GE: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, 0))
            break;
        if (d >= id)
            return 1;
        break;
    }
    case AICOND_NEAREST_ENEMY_LE: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, 0))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case AICOND_NEAREST_OBJECT_GE: {
        float d;
        if (!FieldObj_FindNearest(&actor->position, 0x1000, 0x10020, &d))
            break;
        if (d >= id)
            return 1;
        break;
    }
    case AICOND_NEAREST_OBJECT_LE: {
        float d;
        if (!FieldObj_FindNearest(&actor->position, 0x1000, 0x10020, &d))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case AICOND_FIRST_LOCK_OFF:
        if (!actor->firstLock)
            return 1;
        break;
    case AICOND_EVENT:
        if (actor->aiEvents & id)
            return 1;
        break;
    case AICOND_PARTNER_EVENT: {
        Actor *other = actor->partner;
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case AICOND_FRAME_GE:
        if (actor->frameCounter >= id)
            return 1;
        break;
    case AICOND_FRAME_LE:
        if (actor->frameCounter <= id)
            return 1;
        break;
    case AICOND_LEADER_EVENT: {
        Actor *other = actor->leader;
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case AICOND_STATE_ON:
        if (actor->stateFlags & id)
            return 1;
        break;
    case AICOND_STATE_OFF:
        if (!(actor->stateFlags & id))
            return 1;
        break;
    case AICOND_SECOND_LOCK_OFF:
        if (!actor->secondLock)
            return 1;
        break;
    case 0x4B:
        if (actor->f3C8 >= id)
            return 1;
        break;
    case 0x4C:
        if (actor->f3C8 <= id)
            return 1;
        break;
    case 0x4D:
        if (actor->f3C8 == id)
            return 1;
        break;
    case AICOND_FOE_TARGETABLE: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (Actor_IsTargetable(other, 0))
            return 1;
        break;
    }
    case 0x40:
    case 0x41:
    case 0x42:
    case 0x4F:
        return 0;
    case 0x50:
        break;
    case AICOND_ROUND:
        if (Day_GetRound() == id)
            return 1;
        break;
    case AICOND_CHAPTER:
        if (g_Save.chapter == id)
            return 1;
        break;
    case 0x53:
        if (FieldObj_CountByFlags(0x1000, 0x1010020) == id)
            return 1;
        break;
    case AICOND_BATTLE_COUNT:
        if (g_Save.battleCount == id)
            return 1;
        break;
    case AICOND_ENEMY_NEAR: {
        float d;
        Actor *other = Actor_FindNearestByLevel(actor, &d, 0, 0);
        if (!other || (other->stateFlags & ACTOR_STATE_DISABLED) || (other->flags & ACTOR_UNLINKED))
            break;
        if (d < 12.0f) {
            if (actor->aiEvents & 0x40000)
                break;
            actor->aiEvents |= 0x40000;
            return 1;
        }
        actor->aiEvents &= ~0x40000;
        break;
    }
    case AICOND_LEADER_ID: {
        Actor *other = actor->leader;
        if (!other)
            break;
        if (other->id == id)
            return 1;
        break;
    }
    case AICOND_EVENT_ID:
        if (actor->aiEventId == id)
            return 1;
        break;
    case AICOND_NOT_TALKING:
        if (!DungeonHud_IsTalking())
            return 1;
        break;
    case AICOND_GOAL_NOT:
        if (actor->aiGoal != id)
            return 1;
        break;
    case AICOND_PLAYER_ID:
        if (g_Save.playerId == id)
            return 1;
        break;
    case AICOND_TIMER_OVER:
        if (!actor->aiTimer)
            return 1;
        break;
    case AICOND_RANDOM_TIMER_OVER:
        if (!actor->aiRandomTimer)
            return 1;
        break;
    case AICOND_HUNTED_NEAR: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, s_hunt_e))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case AICOND_SERVANT_FLAG: {
        switch (g_Save.servantId) {
        case CHARA_SABER:
            if (Flag_Get(0x8B5))
                return id;
            break;
        case CHARA_ARCHER:
            if (Flag_Get(0x8BD))
                return id;
            break;
        case CHARA_CASTER:
            if (Flag_Get(0x8C5))
                return id;
            break;
        }
        return id ^ 1;
    }
    case 0x5F:
        break;
    case AICOND_AREA_NOT:
        if (g_GameState.area != id)
            return 1;
        break;
    case AICOND_SAME_FLOOR:
        if (Area_GetFloor(g_GameState.area) == Area_GetFloor(id))
            return 1;
        break;
    case AICOND_FIELD_FLAG_ON:
        if (Field_GetFlags() & id)
            return 1;
        break;
    case AICOND_FIELD_FLAG_OFF:
        if (!(Field_GetFlags() & id))
            return 1;
        break;
    case AICOND_FOE_EVENT: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case AICOND_MASTER_MP_HALF:
        if (!Actor_CheckMasterMpHalf(actor)) {
            actor->aiGoal = 2;
            break;
        }
        return 1;
    case AICOND_STORY_IS:
        if (Var_Get(VAR_STORY_PROGRESS) != id) {
            actor->aiGoal = 2;
            break;
        }
        return 1;
    case AICOND_STORY_PAST:
        if (Area_IsStoryPast())
            return 1;
        break;
    case AICOND_ESCAPED_LAST_BATTLE:
        if (Field_EscapedLastBattle())
            return 1;
        break;
    case AICOND_FLAG_ON_2:
        if (Flag_Get(id))
            return 1;
        break;
    case AICOND_FLAG_OFF_2:
        if (!Flag_Get(id))
            return 1;
        break;
    case AICOND_STORY_GE:
        if (Var_Get(VAR_STORY_PROGRESS) >= id)
            return 1;
        break;
    case AICOND_STORY_LE:
        if (Var_Get(VAR_STORY_PROGRESS) <= id)
            return 1;
        break;
    case AICOND_MELTLILITH_NEAR: {
        Actor *other = Actor_FindByName(s_mll);
        if (!other)
            break;
        if ((other->stateFlags & ACTOR_STATE_DISABLED) || (other->flags & ACTOR_UNLINKED))
            break;
        int c = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &other->position, &actor->position);
        if (c == -1 || c < 4) {
            Vec3WA d;
            Vec3WA u;
            Sub(u, other->position, actor->position);
            d = u;
            if (Vfpu_Sqrtf(d.x * d.x + d.y * d.y + d.z * d.z) <= id)
                return 1;
        } else if (c * 4 <= id)
            return 1;
        break;
    }
    case 0x6E: {
        Actor *other = (Actor *)Field_Get();
        if (!other)
            break;
        if (other->respawnTime == id)
            return 1;
        break;
    }
    case AICOND_PLAYING_ACTION:
        if (((int *)actor->motionSet) && actor->action == id && !(*((int *)actor->motionSet) & 2))
            return 1;
        break;
    case 0x70:
        if (Var_Get(0x64) == id)
            return 1;
        break;
    case AICOND_AREA:
        if (g_GameState.area == id)
            return 1;
        break;
    case 0x72:
        if (!Flag_Get(0x11DA))
            break;
        Flag_Set(0x11DA, 0);
        Field_SetFlag(0x1000000);
        return 1;
    }
    return 0;
}
