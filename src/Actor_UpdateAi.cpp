#include "game/actor.h"
#include "game/script.h"
#include "game/save.h"
struct Par { char p[0x24]; int attackRate, pauseRate, pauseMax, pauseMin; };

extern "C" {
int rand(void);
int Party_IsDown(void);
void ScriptContext_SetActor(Actor *);
void Actor_UpdateAiStub(Actor *);
void Actor_RunAiScript(Actor *, int, int);
int Event_IsActive(void);

void Actor_ResetAiDash(Actor *);
void Actor_ResetAiPause(Actor *);
void Actor_HaltMove(Actor *);
void Actor_RestartAiCycle(Actor *);
}
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline int Range(int hi, int lo) { int n = hi - lo; if (n == 0) return lo; return lo + rand() % n; }
extern "C" void Actor_UpdateAi(Actor *actor)
{
    if (!((*(int *)&g_GameState.flags) & 0x40))
        return;
    if (!(actor->flags & 0x1000) && (actor->fadeStep == 5 || (actor->flags & 4)))
        return;
    if (actor->flags & 0x90000000)
        return;
    if (Party_IsDown())
        return;
    if (actor->hidden)
        return;
    ScriptContext_SetActor(actor);
    Actor_UpdateAiStub(actor);
    Actor_RunAiScript(actor, actor->aiScript, 1);
    if (Event_IsActive())
        return;
    if (actor->options & 0x8080)
        return;
    Script_Update(&actor->script2, 0);
    if (!(actor->options & 0x180)) {
        if (actor->dashTimer && --actor->dashTimer == 0) {
            int r = rand() % 100 + 1;
            if (r <= ((Par *)actor->aiParams)->attackRate)
                actor->aiFlags |= 8;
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
            int r = rand() % 100 + 1;
            Par *p = ((Par *)actor->aiParams);
            if (r <= p->pauseRate) {
                actor->pauseTime = Range(p->pauseMin, p->pauseMax) << 8;
                Actor_HaltMove(actor);
            } else
                Actor_ResetAiPause(actor);
        }
        if (actor->flags & 0x1000) {
            if (actor->aiCycleActive) {
                if (--actor->aiCycleActive == 0)
                    Actor_RestartAiCycle(actor);
            } else if (actor->aiCycleWait && --actor->aiCycleWait == 0) {
                Rng g;
                actor->aiCycleActive = g.next() % 90 + 60;
            }
        }
    }
    if (actor->aiTimer)
        actor->aiTimer--;
    if (actor->aiRandomTimer)
        actor->aiRandomTimer--;
}
