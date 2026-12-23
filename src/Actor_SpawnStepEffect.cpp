#include "game/actor.h"

extern "C" {
int Footstep_GetEffectId(void);
int *BgField_Get(void);
ActorEffect *EffectSystem_Create(int, int);
void Effect_SetMatrix(ActorEffect *, void *);
float Effect_GetMaxLife(ActorEffect *);
void Effect_Delete(ActorEffect *);
inline bool Live(ActorEffect *t) { return t->f0 && t->f4 && t->f8; }
inline bool Live7(ActorEffect *u) { if (!u) return false; return u->f0 && u->f4 && u->f8; }
inline float Time5(ActorEffect *t) { float f = 0.0f; ActorEffect *u = t; bool r = u->f0 && u->f4 && u->f8; if (r) f = Effect_GetMaxLife(t); return f; }
void Actor_SpawnStepEffect(Actor *s, void *mat)
{
    int id = Footstep_GetEffectId();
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
                t = s->effects[i] = EffectSystem_Create(id, 1);
                if (t)
                    Effect_SetMatrix(t, mat);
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
                Effect_Delete(s->effects[pick]);
            ActorEffect *t = s->effects[pick] = EffectSystem_Create(id, 1);
            if (t)
                Effect_SetMatrix(t, mat);
        }
    }
}
}
