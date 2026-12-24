extern "C" {
#include "game/actor_funcs.h"
#include "game/funcs.h"
#include "game/vec.h"
#include "game/actor_actions.h"

extern int g_Sound;
int Event_IsActive(int);
void Vfpu_Vec3Sub(Vec3A *, const Vec3WA *, const Vec3WA *);
void Sound_PlaySeAtPos(int, int, Vec3A *, float, float, float, float);
int Chara_GetMaxHp(Actor *);
void Chara_SetHp(Actor *, int);
int Chara_GetMaxMp(Actor *);
void Chara_SetMp(Actor *, int);

static inline void PlaySpawnSound(Vec3A &origin, const Vec3A *position)
{
    if (position)
        origin = *position;
    Sound_PlaySeAtPos(g_Sound, 63, &origin, 5.0f, 24.0f, 1.0f, 0.0f);
}

void Actor_UpdateRespawn(Actor *actor)
{
    if (Flag_Get(73))
        return;
    if (!(actor->flags & ACTOR_WAITING_RESPAWN))
        return;
    if (actor->respawnEvent == -1 || Event_IsActive(actor->respawnEvent))
        return;
    if (--actor->respawnTime > 0)
        return;
    Actor *player = Actor_FindByKind(0);
    if (player) {
        Vec3A delta, origin, diff;
        Vfpu_Vec3Sub(&diff, &player->position, &actor->spawnPos);
        delta.x = diff.x;
        delta.y = diff.y;
        delta.z = diff.z;
        float distance = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
        if (distance < 64.0f) {
            actor->respawnTime = 0;
            return;
        }
        if (distance < 144.0f) {
            PlaySpawnSound(origin, (const Vec3A *)&actor->spawnPos);
        }
    }
    Actor_SetPosVec(actor, &actor->spawnPos);
    Actor_SetAiState(actor, 0);
    ActorMgr_Link(actor);
    actor->flags &= ~(ACTOR_DEFEATED | ACTOR_WAITING_RESPAWN);
    Actor_StartOverlay(actor, 10, 3, 0, -1);
    Actor_SetAction(actor, ACTION_IDLE, 0);
    Chara_SetHp(actor, Chara_GetMaxHp(actor));
    Chara_SetMp(actor, Chara_GetMaxMp(actor));
    actor->fadeStep = 5;
    actor->safeTime = 0;
    actor->flags |= ACTOR_DISTANCE_FADING;
    actor->motionSet->flags &= ~4;
}
}
