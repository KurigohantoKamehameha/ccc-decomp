#include "game/osioki.h"

extern "C" {
extern const char Osioki_Unload_method[1];
extern void Effect_RequestEnd(int);
extern int EffectSystem_IsAlive(int);
extern void Osioki_SetPhase(void *, int);
extern void Osioki_SetState(void *, const char *, void *);

void Osioki_UpdateClose(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        if (osioki->effect)
            Effect_RequestEnd((int)osioki->effect);
        Osioki_SetPhase(((char *)&osioki->state), 1);
        break;
    case 1:
        if (osioki->effect) {
            if (!EffectSystem_IsAlive((int)osioki->effect)) {
                osioki->effect = 0;
                Osioki_SetState(((char *)&osioki->state), Osioki_Unload_method, 0);
            }
        } else {
            Osioki_SetState(((char *)&osioki->state), Osioki_Unload_method, 0);
        }
        break;
    }
}
}
