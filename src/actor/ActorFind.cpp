#include "game/addr.h"
#include "game/unsized.h"
#include "game/area_shape.h"
#include "game/path_funcs.h"
#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/area_shape_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/effect.h"
#include "game/field_effect_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/libc_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/vec.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
extern const char s_player_2[UNSIZED], s_master[UNSIZED], s_servant[UNSIZED], s_tplayer[UNSIZED], s_tmaster[UNSIZED],
    s_tservant[UNSIZED], s_talkchar[UNSIZED];
}

Actor *Actor_GetPartnerOrLeader(Actor *actor)
{
    if (actor->leader)
        return actor->leader;
    if (actor->partner)
        return actor->partner;
    return 0;
}

Actor *Actor_FindByKind(int kind)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        for (ActorLink *node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->kind == kind)
                return actor;
        }
    }
    return 0;
}

Actor *Actor_GetAt(unsigned int index)
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        for (ActorLink *node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (count == index)
                return actor;
            count++;
        }
    }
    return 0;
}

Actor *Actor_FindById(int id)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        for (ActorLink *node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->id == id)
                return actor;
        }
    }
    return 0;
}

Actor *Actor_FindByName(const char *name)
{
    if (strcmp(s_player_2, name)) {
        if (strcmp(s_master, name)) {
            if (strcmp(s_servant, name)) {
                if (strcmp(s_tplayer, name)) {
                    if (strcmp(s_tmaster, name)) {
                        if (strcmp(s_tservant, name)) {
                            if (strcmp(s_talkchar, name)) {
                                Actor *actor = Actor_FindByExactName(name);
                                if (!actor) {
                                    int id = Chara_FindIdByName(name);
                                    if (id != -1)
                                        return Actor_FindById(id);
                                    return 0;
                                }
                                return actor;
                            }
                            return (Actor *)FieldTrigger_GetCurrentActor();
                        }
                        return Actor_FindByKind(ACTOR_KIND_RIVAL_SERVANT);
                    }
                    return Actor_FindByKind(ACTOR_KIND_RIVAL_MASTER);
                }
                return Actor_FindByKind(ACTOR_KIND_RIVAL_MASTER);
            }
            return Actor_FindByKind(ACTOR_KIND_SERVANT);
        }
        return Actor_FindByKind(ACTOR_KIND_PLAYER);
    }
    return Actor_FindByKind(ACTOR_KIND_PLAYER);
}

Actor *Actor_FindByExactName(const char *name)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (strcmp(actor->name, name) == 0)
                return actor;
        }
    }
    return 0;
}

Actor *Actor_FindByLeader(Actor *leader)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].link;
        for (ActorLink *next = link->next; next != link; next = next->next) {
            Actor *actor = next->actor;
            if (actor->leader == leader)
                return actor;
        }
    }
    return 0;
}

inline void SubTo(Vec3WA &o, const Vec3WA &a, const Vec3WA &b)
{
    Vec3A r;
    Vfpu_Vec3Sub(&r, &a, &b);
    o.x = r.x;
    o.y = r.y;
    o.z = r.z;
}

Actor *Actor_FindNearestTarget(Actor *self, float range, int unused)
{
    Actor *best = 0;
    float nearest = 99999.9f;
    Vec3WA d;
    for (int i = 0; i < 4; i++) {
        if (self->group == i)
            continue;
        ActorLink *head = &g_ActorMgr[i].node;
        for (ActorLink *link = head->next; link != head; link = link->next) {
            Actor *other = link->actor;
            if (other->actionFlags & 2)
                continue;
            if (other->stateFlags & 0x400)
                continue;
            if (other->flags & ACTOR_IS_PARTNER)
                continue;
            if (!Actor_IsTargetable(other, 0))
                continue;
            Vec3WA u;
            Vec3WA *pu = &u;
            SubTo(u, self->position, other->position);
            d = u;
            float value = Length(d);
            if (value > range)
                continue;
            if (value > nearest)
                continue;
            nearest = value;
            best = other;
        }
    }
    return best;
}

int Actor_IsTargetable(Actor *actor, int ignoreAttack)
{
    if (actor->flags & (ACTOR_IN_AUTO_BATTLE | ACTOR_DEFEATED))
        return 0;
    if (!(actor->stateFlags & 0x4000000) || !ignoreAttack) {
        if (actor->actionFlags & 1)
            return 0;
        if (actor->stateFlags & 0x200)
            return 0;
    }
    if (!(actor->stateFlags & ACTOR_STATE_UNTARGETABLE) && !CharaId_IsNpc(actor->id) && !actor->blinkTime) {
        return 1;
    }
    return 0;
}

void Actor_ShowByName(const char *name, int enabled)
{
    Actor *actor = Actor_FindByName(name);
    if (!actor)
        return;
    if (!enabled) {
        if (actor->flags & ACTOR_UNLINKED)
            return;
        int count = FieldEffect_CountByActor(name);
        int i;
        for (i = 0; i < count; ++i) {
            Effect *effect = FieldEffect_GetByActor(name, i);
            if (effect && (effect->key == 0x11F4000 || effect->key == 0x11F4002))
                FieldEffect_Delete((Addr)effect);
        }
        ActorMgr_Unlink(actor);
        unsigned int *flags = (unsigned int *)AreaShape_FindByActor(actor);
        if (flags)
            *flags |= AREA_SHAPE_DISABLED;
    } else {
        if (!(actor->flags & ACTOR_UNLINKED))
            return;
        ActorMgr_Link(actor);
        unsigned int *flags = (unsigned int *)AreaShape_FindByActor(actor);
        if (flags)
            *flags &= ~1u;
    }
}

Actor *Actor_FindByNameOrId(const char *name)
{
    int id = Chara_FindIdByName(name);
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (strcmp(actor->name, name) == 0 || id == actor->id)
                return actor;
        }
    }
    return 0;
}

Actor *Actor_FindTargetableByName(const char *name)
{
    int id = Chara_FindIdByName(name);
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if ((strcmp(actor->name, name) == 0 || id == actor->id) && Actor_IsTargetable(actor, 0))
                return actor;
        }
    }
    return 0;
}

Actor *Actor_FindByIdVariant(int id, int modelVariant, int variant)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (actor->id == id && actor->modelVariant == modelVariant && actor->variant == variant)
                return actor;
        }
    }
    return 0;
}

int Actor_CompareLevel(Actor *actor, Actor *other)
{
    int result;
    int otherLevel = Chara_GetLevel(other);
    int level = Chara_GetLevel(actor);
    if (otherLevel - level >= 4) {
        result = 0;
    } else {
        if (otherLevel - level < -1) {
            result = 2;
        } else {
            result = 1;
        }
    }
    return result;
}

Actor *Actor_FindNearestByLevel(Actor *self, float *distanceOut, int levelClass, const char *name)
{
    Actor *best = 0;
    float bestDistance = 99999.9f;
    Vec3WA position, otherPosition, offset;
    Actor_GetPos(self, &position);
    for (ActorLink *link = g_ActorMgr[1].node.next; link != &g_ActorMgr[1].node; link = link->next) {
        Actor *other = link->actor;
        if (self->group == 1 && (other->kind == ACTOR_KIND_RIVAL_MASTER || other->kind == ACTOR_KIND_RIVAL_SERVANT))
            continue;
        if (name && strcmp(other->name, name))
            continue;
        float distance;
        if (!Actor_IsTargetable(other, 0))
            continue;
        if (!CharaId_IsEnemy(other->id))
            continue;
        if (levelClass != -1 && Actor_CompareLevel(self, other) != levelClass)
            continue;
        Actor_GetPos(other, &otherPosition);
        int cells = NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &position, &otherPosition);
        if (cells == -1 || cells < 4) {
            Vec3WA u;
            Vec3WA *pu = &u;
            Sub(u, position, otherPosition);
            offset = u;
            distance = Vfpu_Sqrtf(offset.x * offset.x + offset.y * offset.y + offset.z * offset.z);
        } else
            distance = cells * 4;
        if (distance > bestDistance)
            continue;
        best = other;
        bestDistance = distance;
    }
    if (distanceOut)
        *distanceOut = bestDistance;
    return best;
}

extern "C" Actor *Actor_FindByMotionPath(const char *path)
{
    char dir[256];
    memset(dir, 0, 255);
    Path_StripExt(path, dir);
    Path_GetDir(dir, dir);
    *(dir + strlen(dir + 4) - 1) = '\0';
    return Actor_FindByName(dir + 4);
}
