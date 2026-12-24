#include "game/osioki.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/osioki_funcs.h"

extern "C" {
extern const char Osioki_Unload_method[1];
extern void Osioki_SetState(void *, const char *, void *);

void Osioki_UpdateClose(Osioki *osioki)
{
    switch (osioki->state.phase) {
    case 0:
        if (osioki->effect)
            Effect_RequestEnd((Effect *)osioki->effect);
        Osioki_SetPhase(&osioki->state, 1);
        break;
    case 1:
        if (osioki->effect) {
            if (!EffectSystem_IsAlive((BattleObject *)osioki->effect)) {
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
