#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/vec_ops.h"

extern "C" {
extern const char s_hunt_e[1], s_mll[1];
float Chara_GetHpPercent(Actor *);
float Chara_GetMpPercent(Actor *);
int FieldObj_CountByFlags(int, int);
int Flag_Get(int);
void Flag_Set(int, int);
void *BgField_GetNavigation(void);
int NavGrid_GetDistance(void *, const Vec3WA *, const Vec3WA *);
void *FieldObj_FindNearest(Vec3WA *, int, int, float *);
int Day_GetRound(void);
int DungeonHud_IsTalking(void);
int Area_GetFloor(int);
int Field_GetFlags(void);
int Var_Get(int);
int Area_IsStoryPast(void);
int Field_EscapedLastBattle(void);
Actor *Field_Get(void);
void Field_SetFlag(int);
}

inline Actor *Foe(Actor *s)
{
    return Actor_FindByKind((s->group ^ 1) * 2);
}

int Actor_CheckAiCondition(Actor *actor, int op, int id)
{
    switch (op) {
    case 0x0:
        if (actor->autoWinCount > id)
            return 1;
        break;
    case 0x1:
        if (actor->autoWinCount < id)
            return 1;
        break;
    case 0x2:
        if (actor->autoWinCount >= id)
            return 1;
        break;
    case 0x3:
        if (actor->autoWinCount <= id)
            return 1;
        break;
    case 0x4:
        if (actor->autoWinCount == id)
            return 1;
        break;
    case 0x5:
        if (actor->treasureCount > id)
            return 1;
        break;
    case 0x6:
        if (actor->treasureCount < id)
            return 1;
        break;
    case 0x7:
        if (actor->treasureCount >= id)
            return 1;
        break;
    case 0x8:
        if (actor->treasureCount <= id)
            return 1;
        break;
    case 0x9:
        if (actor->treasureCount == id)
            return 1;
        break;
    case 0xA:
        if (g_GameState.aiValue > id)
            return 1;
        break;
    case 0xB:
        if (g_GameState.aiValue < id)
            return 1;
        break;
    case 0xC:
        if (g_GameState.aiValue >= id)
            return 1;
        break;
    case 0xD:
        if (g_GameState.aiValue <= id)
            return 1;
        break;
    case 0xE:
        if (g_GameState.aiValue == id)
            return 1;
        break;
    case 0xF:
        if (Chara_GetHpPercent(actor) > id)
            return 1;
        break;
    case 0x10:
        if (Chara_GetHpPercent(actor) < id)
            return 1;
        break;
    case 0x11:
        if (Chara_GetHpPercent(actor) >= id)
            return 1;
        break;
    case 0x12:
        if (Chara_GetHpPercent(actor) <= id)
            return 1;
        break;
    case 0x13:
        if (Chara_GetHpPercent(actor) == id)
            return 1;
        break;
    case 0x14:
        if (Chara_GetMpPercent(actor) > id)
            return 1;
        break;
    case 0x15:
        if (Chara_GetMpPercent(actor) < id)
            return 1;
        break;
    case 0x16:
        if (Chara_GetMpPercent(actor) >= id)
            return 1;
        break;
    case 0x17:
        if (Chara_GetMpPercent(actor) <= id)
            return 1;
        break;
    case 0x18:
        if (Chara_GetMpPercent(actor) == id)
            return 1;
        break;
    case 0x19: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) > id)
            return 1;
        break;
    }
    case 0x1A: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) < id)
            return 1;
        break;
    }
    case 0x1B: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) >= id)
            return 1;
        break;
    }
    case 0x1C: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) <= id)
            return 1;
        break;
    }
    case 0x1D: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetHpPercent(other) == id)
            return 1;
        break;
    }
    case 0x1E: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) > id)
            return 1;
        break;
    }
    case 0x1F: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) < id)
            return 1;
        break;
    }
    case 0x20: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) >= id)
            return 1;
        break;
    }
    case 0x21: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) <= id)
            return 1;
        break;
    }
    case 0x22: {
        Actor *other = Actor_GetPartnerOrLeader(actor);
        if (!other)
            break;
        if (Chara_GetMpPercent(other) == id)
            return 1;
        break;
    }
    case 0x23:
        if (ActorMgr_CountEnemies() > id)
            return 1;
        break;
    case 0x24:
        if (ActorMgr_CountEnemies() < id)
            return 1;
        break;
    case 0x25:
        if (ActorMgr_CountEnemies() >= id)
            return 1;
        break;
    case 0x26:
        if (ActorMgr_CountEnemies() <= id)
            return 1;
        break;
    case 0x27:
        if (ActorMgr_CountEnemies() == id)
            return 1;
        break;
    case 0x28:
        if (FieldObj_CountByFlags(0x1000, 0x10020) > id)
            return 1;
        break;
    case 0x29:
        if (FieldObj_CountByFlags(0x1000, 0x10020) < id)
            return 1;
        break;
    case 0x2A:
        if (FieldObj_CountByFlags(0x1000, 0x10020) >= id)
            return 1;
        break;
    case 0x2B:
        if (FieldObj_CountByFlags(0x1000, 0x10020) <= id)
            return 1;
        break;
    case 0x2C:
        if (FieldObj_CountByFlags(0x1000, 0x10020) == id)
            return 1;
        break;
    case 0x2D:
        if (Flag_Get(id))
            return 1;
        break;
    case 0x2E:
        if (!Flag_Get(id))
            return 1;
        break;
    case 0x2F: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        int c = NavGrid_GetDistance(BgField_GetNavigation(), &other->position, &actor->position);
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
    case 0x30: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        int c = NavGrid_GetDistance(BgField_GetNavigation(), &other->position, &actor->position);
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
    case 0x31: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount > id)
            return 1;
        break;
    }
    case 0x32: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount < id)
            return 1;
        break;
    }
    case 0x33: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount >= id)
            return 1;
        break;
    }
    case 0x34: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount <= id)
            return 1;
        break;
    }
    case 0x35: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->autoWinCount - other->autoWinCount == id)
            return 1;
        break;
    }
    case 0x36: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount > id)
            return 1;
        break;
    }
    case 0x37: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount < id)
            return 1;
        break;
    }
    case 0x38: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount >= id)
            return 1;
        break;
    }
    case 0x39: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount <= id)
            return 1;
        break;
    }
    case 0x3A: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (actor->treasureCount - other->treasureCount == id)
            return 1;
        break;
    }
    case 0x3B: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, 0))
            break;
        if (d >= id)
            return 1;
        break;
    }
    case 0x3C: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, 0))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case 0x3D: {
        float d;
        if (!FieldObj_FindNearest(&actor->position, 0x1000, 0x10020, &d))
            break;
        if (d >= id)
            return 1;
        break;
    }
    case 0x3E: {
        float d;
        if (!FieldObj_FindNearest(&actor->position, 0x1000, 0x10020, &d))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case 0x3F:
        if (!actor->firstLock)
            return 1;
        break;
    case 0x43:
        if (actor->aiEvents & id)
            return 1;
        break;
    case 0x44: {
        Actor *other = actor->partner;
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case 0x45:
        if (actor->frameCounter >= id)
            return 1;
        break;
    case 0x46:
        if (actor->frameCounter <= id)
            return 1;
        break;
    case 0x47: {
        Actor *other = actor->leader;
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case 0x48:
        if (actor->stateFlags & id)
            return 1;
        break;
    case 0x49:
        if (!(actor->stateFlags & id))
            return 1;
        break;
    case 0x4A:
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
    case 0x4E: {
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
    case 0x51:
        if (Day_GetRound() == id)
            return 1;
        break;
    case 0x52:
        if (g_Save.chapter == id)
            return 1;
        break;
    case 0x53:
        if (FieldObj_CountByFlags(0x1000, 0x1010020) == id)
            return 1;
        break;
    case 0x54:
        if (g_Save.battleCount == id)
            return 1;
        break;
    case 0x55: {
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
    case 0x56: {
        Actor *other = actor->leader;
        if (!other)
            break;
        if (other->id == id)
            return 1;
        break;
    }
    case 0x57:
        if (actor->aiEventId == id)
            return 1;
        break;
    case 0x58:
        if (!DungeonHud_IsTalking())
            return 1;
        break;
    case 0x59:
        if (actor->aiGoal != id)
            return 1;
        break;
    case 0x5A:
        if (g_Save.playerId == id)
            return 1;
        break;
    case 0x5B:
        if (!actor->aiTimer)
            return 1;
        break;
    case 0x5C:
        if (!actor->aiRandomTimer)
            return 1;
        break;
    case 0x5D: {
        float d;
        if (!Actor_FindNearestByLevel(actor, &d, -1, s_hunt_e))
            break;
        if (d <= id)
            return 1;
        break;
    }
    case 0x5E: {
        switch (g_Save.servantId) {
        case 17:
            if (Flag_Get(0x8B5))
                return id;
            break;
        case 18:
            if (Flag_Get(0x8BD))
                return id;
            break;
        case 19:
            if (Flag_Get(0x8C5))
                return id;
            break;
        }
        return id ^ 1;
    }
    case 0x5F:
        break;
    case 0x60:
        if (g_GameState.area != id)
            return 1;
        break;
    case 0x61:
        if (Area_GetFloor(g_GameState.area) == Area_GetFloor(id))
            return 1;
        break;
    case 0x62:
        if (Field_GetFlags() & id)
            return 1;
        break;
    case 0x63:
        if (!(Field_GetFlags() & id))
            return 1;
        break;
    case 0x64: {
        Actor *other = Foe(actor);
        if (!other)
            break;
        if (other->aiEvents & id)
            return 1;
        break;
    }
    case 0x65:
        if (!Actor_CheckMasterMpHalf(actor)) {
            actor->aiGoal = 2;
            break;
        }
        return 1;
    case 0x66:
        if (Var_Get(0) != id) {
            actor->aiGoal = 2;
            break;
        }
        return 1;
    case 0x67:
        if (Area_IsStoryPast())
            return 1;
        break;
    case 0x68:
        if (Field_EscapedLastBattle())
            return 1;
        break;
    case 0x69:
        if (Flag_Get(id))
            return 1;
        break;
    case 0x6A:
        if (!Flag_Get(id))
            return 1;
        break;
    case 0x6B:
        if (Var_Get(0) >= id)
            return 1;
        break;
    case 0x6C:
        if (Var_Get(0) <= id)
            return 1;
        break;
    case 0x6D: {
        Actor *other = Actor_FindByName(s_mll);
        if (!other)
            break;
        if ((other->stateFlags & ACTOR_STATE_DISABLED) || (other->flags & ACTOR_UNLINKED))
            break;
        int c = NavGrid_GetDistance(BgField_GetNavigation(), &other->position, &actor->position);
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
        Actor *other = Field_Get();
        if (!other)
            break;
        if (other->respawnTime == id)
            return 1;
        break;
    }
    case 0x6F:
        if (((int *)actor->motionSet) && actor->action == id && !(*((int *)actor->motionSet) & 2))
            return 1;
        break;
    case 0x70:
        if (Var_Get(0x64) == id)
            return 1;
        break;
    case 0x71:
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
