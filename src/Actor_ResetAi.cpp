#include "game/actor.h"
#include "game/rng.h"

struct __attribute__((aligned(16))) ZeroVec3 {
    float x, y, z;
    ZeroVec3() : x(0.0f), y(0.0f), z(0.0f) {}
};

extern "C" {
void *memset(void *, int, unsigned int);
void Actor_InitAiScript(Actor *);

void Actor_ResetAi(Actor *actor)
{
    memset(&actor->script2, 0, 0x180);
    actor->aiState = 0;
    ZeroVec3 zero;
    (ZeroVec3 &)actor->spawnPos = zero;
    (ZeroVec3 &)actor->f390 = zero;
    (ZeroVec3 &)actor->pathGoal = zero;
    actor->pathId = -1;
    actor->pathFrom = -1;
    actor->pathTo = -1;
    actor->aiFlags = 0;
    actor->homeRange = 5.0f;
    actor->arriveDistance = 15.0f;
    actor->pauseTime = 0;
    actor->patrolPoint = 0;
    actor->aiCycleWait = 0;
    actor->aiCycleActive = 0;
    actor->f3C8 = 0;
    actor->autoBattleTimer = 0;
    actor->aiTimer = 0;
    Rng rng;
    actor->aiRandomTimer = rng.Next() % 900 + 900;
    Actor_InitAiScript(actor);
}
}
