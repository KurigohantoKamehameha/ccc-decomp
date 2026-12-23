#include "game/actor.h"

extern "C" {
int func_0880843C(void);
int *BgField_Get(void);
ActorEffect *func_089566C4(int, int);
void func_08954C50(ActorEffect *, void *);
float func_08954C9C(ActorEffect *);
void func_08954C00(ActorEffect *);
inline bool Live(ActorEffect *t) { return t->f0 && t->f4 && t->f8; }
inline bool Live7(ActorEffect *u) { if (!u) return false; return u->f0 && u->f4 && u->f8; }
inline float Time5(ActorEffect *t) { float f = 0.0f; ActorEffect *u = t; bool r = u->f0 && u->f4 && u->f8; if (r) f = func_08954C9C(t); return f; }
void func_0880BD10(Actor *s, void *mat)
{
    int id = func_0880843C();
    int area = -1;
    int *bg = BgField_Get();
    if (bg)
        area = *bg;
    if (area != -1 && id != -1) {
        int n = area != 0x3C ? 4 : 8;
        float best = 9999.0f;
        bool done = false;
        int pick = -1;
        for (int i = 0; i < n; i++) {
            ActorEffect *t = s->effects[i];
            if (!t) {
                done = true;
                t = s->effects[i] = func_089566C4(id, 1);
                if (t)
                    func_08954C50(t, mat);
                break;
            }
            float age = Time5(t);
            if (age <= best) {
                best = age;
                pick = i;
            }
        }
        if (!done) {
            if (Live7(s->effects[pick]))
                func_08954C00(s->effects[pick]);
            ActorEffect *t = s->effects[pick] = func_089566C4(id, 1);
            if (t)
                func_08954C50(t, mat);
        }
    }
}
}
