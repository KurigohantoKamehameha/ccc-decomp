#include "game/battle_events.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"

void BattleUnit_DeleteEffects(EventState *state, int mask)
{
    if (state->events.size()) {
        if (!mask) {
            BattleUnit_DeleteAllEffects((BattleUnit *)state);
        } else {
            List<BattleEvent>::iterator it = state->events.begin();
            while (it != state->events.end()) {
                BattleEvent event = *it;
                int remove = 0;
                if ((mask & 1) && (event.flags & 1) && EffectSystem_IsAlive((int)event.object))
                    remove = 1;
                if ((mask & 4) && (event.flags & 4) && EffectSystem_IsAlive((int)event.object))
                    remove = 1;
                if ((mask & 8) && (event.flags & 8) && EffectSystem_IsAlive((int)event.object))
                    remove = 1;
                if ((mask & 0x100) && (event.flags & 0x100) && EffectSystem_IsAlive((int)event.object))
                    remove = 1;
                if (remove) {
                    Effect_Delete((Effect *)event.object);
                    it = state->events.erase(it);
                } else {
                    it++;
                }
            }
        }
    }
}
