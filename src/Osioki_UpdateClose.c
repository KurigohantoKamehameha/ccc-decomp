#include "game/osioki.h"

extern const char Osioki_Unload_method[1];
extern void Effect_RequestEnd(int);
extern int EffectSystem_IsAlive(int);
extern void Osioki_SetPhase(void *, int);
extern void Osioki_SetState(void *, const char *, void *);
void Osioki_UpdateClose(Osioki *s)
{
    switch (s->state.phase) {
    case 0:
        if (s->effect)
            Effect_RequestEnd(s->effect);
        Osioki_SetPhase(((char *)&s->state), 1);
        break;
    case 1:
        if (s->effect) {
            if (!EffectSystem_IsAlive(s->effect)) {
                s->effect = 0;
                Osioki_SetState(((char *)&s->state), Osioki_Unload_method, 0);
            }
        } else {
            Osioki_SetState(((char *)&s->state), Osioki_Unload_method, 0);
        }
        break;
    }
}
