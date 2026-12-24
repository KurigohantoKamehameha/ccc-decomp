#include "game/actor_funcs.h"

extern "C" {
int Footstep_GetEffectId(void);
int *BgField_Get(void);
ActorEffect *EffectSystem_Create(int, int);
void Effect_SetMatrix(ActorEffect *, void *);
float Effect_GetMaxLife(ActorEffect *);
void Effect_Delete(ActorEffect *);

inline bool Live(ActorEffect *t)
{
    return t->data && t->list && t->tracks;
}

inline bool Live7(ActorEffect *u)
{
    if (!u)
        return false;
    return u->data && u->list && u->tracks;
}

inline float Time5(ActorEffect *t)
{
    float f = 0.0f;
    ActorEffect *u = t;
    bool r = u->data && u->list && u->tracks;
    if (r)
        f = Effect_GetMaxLife(t);
    return f;
}

void Actor_SpawnStepEffect(Actor *actor, Mat4Axes *mat)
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
            ActorEffect *t = actor->effects[i];
            if (!t) {
                done = true;
                t = actor->effects[i] = EffectSystem_Create(id, 1);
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
            if (Live7(actor->effects[pick]))
                Effect_Delete(actor->effects[pick]);
            ActorEffect *t = actor->effects[pick] = EffectSystem_Create(id, 1);
            if (t)
                Effect_SetMatrix(t, mat);
        }
    }
}
}
