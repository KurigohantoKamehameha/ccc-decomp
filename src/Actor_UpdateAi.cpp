#include "game/actor_funcs.h"
#include "game/script.h"
#include "game/save.h"
#include "game/rng.h"
#include "game/game_flags.h"
#include "game/event_funcs.h"
#include "game/libc_funcs.h"
#include "game/party_funcs.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"

inline int PickInRange(int max, int min)
{
    int span = max - min;
    if (span == 0)
        return min;
    return min + rand() % span;
}

void Actor_UpdateAi(Actor *actor)
{
    if (!((*(int *)&g_GameState.flags) & GAME_DUNGEON))
        return;
    if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && (actor->fadeStep == 5 || (actor->flags & ACTOR_CULLED)))
        return;
    if (actor->flags & 0x90000000)
        return;
    if (Party_IsDown())
        return;
    if (actor->hidden)
        return;
    ScriptContext_SetActor(actor);
    Actor_UpdateAiStub(actor);
    Actor_RunAiScript(actor, (int *)actor->aiScript, 1);
    if (Event_IsActive())
        return;
    if (actor->options & 0x8080)
        return;
    Script_Update(&actor->script2, 0);
    if (!(actor->options & 0x180)) {
        if (actor->dashTimer && --actor->dashTimer == 0) {
            int roll = rand() % 100 + 1;
            if (roll <= actor->aiParams->dashChance)
                actor->aiFlags |= ACTOR_AI_DASH;
            else
                Actor_ResetAiDash(actor);
        }
        if (actor->pauseTime) {
            actor->pauseTime -= 0x100;
            if (actor->pauseTime <= 0) {
                actor->pauseTime = 0;
                Actor_ResetAiPause(actor);
            }
        } else if (actor->pauseTimer && --actor->pauseTimer == 0) {
            int roll = rand() % 100 + 1;
            ActorAiParams *params = actor->aiParams;
            if (roll <= params->pauseChance) {
                actor->pauseTime = PickInRange(params->pauseTimeMax, params->pauseTimeMin) << 8;
                Actor_HaltMove(actor);
            } else
                Actor_ResetAiPause(actor);
        }
        if (actor->flags & ACTOR_ALWAYS_ACTIVE) {
            if (actor->aiCycleActive) {
                if (--actor->aiCycleActive == 0)
                    Actor_RestartAiCycle(actor);
            } else if (actor->aiCycleWait && --actor->aiCycleWait == 0) {
                Rng rng;
                actor->aiCycleActive = rng.Next() % 90 + 60;
            }
        }
    }
    if (actor->aiTimer)
        actor->aiTimer--;
    if (actor->aiRandomTimer)
        actor->aiRandomTimer--;
}
