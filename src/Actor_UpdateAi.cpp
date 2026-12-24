#include "game/actor.h"
#include "game/script.h"
struct Par { char p[0x24]; int f24, f28, f2C, f30; };

struct GS { int f0, f4; };
extern "C" {
extern GS g_GameState;
int rand(void);
int Party_IsDown(void);
void ScriptContext_SetActor(Actor *);
void func_0882A3C0(Actor *);
void Actor_RunAiScript(Actor *, int, int);
int Event_IsActive(void);

void Actor_ResetAiDash(Actor *);
void Actor_ResetAiPause(Actor *);
void Actor_HaltMove(Actor *);
void func_0882A5C8(Actor *);
}
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline int Range(int hi, int lo) { int n = hi - lo; if (n == 0) return lo; return lo + rand() % n; }
extern "C" void Actor_UpdateAi(Actor *s)
{
    if (!(g_GameState.f4 & 0x40))
        return;
    if (!(s->flags & 0x1000) && (s->f70 == 5 || (s->flags & 4)))
        return;
    if (s->flags & 0x90000000)
        return;
    if (Party_IsDown())
        return;
    if (s->hidden)
        return;
    ScriptContext_SetActor(s);
    func_0882A3C0(s);
    Actor_RunAiScript(s, s->aiScript, 1);
    if (Event_IsActive())
        return;
    if (s->options & 0x8080)
        return;
    Script_Update(&s->script2, 0);
    if (!(s->options & 0x180)) {
        if (s->dashTimer && --s->dashTimer == 0) {
            int r = rand() % 100 + 1;
            if (r <= ((Par *)s->aiParams)->f24)
                s->aiFlags |= 8;
            else
                Actor_ResetAiDash(s);
        }
        if (s->pauseTime) {
            s->pauseTime -= 0x100;
            if (s->pauseTime <= 0) {
                s->pauseTime = 0;
                Actor_ResetAiPause(s);
            }
        } else if (s->pauseTimer && --s->pauseTimer == 0) {
            int r = rand() % 100 + 1;
            Par *p = ((Par *)s->aiParams);
            if (r <= p->f28) {
                s->pauseTime = Range(p->f30, p->f2C) << 8;
                Actor_HaltMove(s);
            } else
                Actor_ResetAiPause(s);
        }
        if (s->flags & 0x1000) {
            if (s->f3C4) {
                if (--s->f3C4 == 0)
                    func_0882A5C8(s);
            } else if (s->f3C0 && --s->f3C0 == 0) {
                Rng g;
                s->f3C4 = g.next() % 90 + 60;
            }
        }
    }
    if (s->aiTimer)
        s->aiTimer--;
    if (s->aiRandomTimer)
        s->aiRandomTimer--;
}
