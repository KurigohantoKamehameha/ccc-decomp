#include "game/battle_events.h"

extern "C" void Effect_Delete(BattleObject *);
extern "C" void BattleUnit_DeleteAllEffects(EventState *);

extern "C" void BattleUnit_DeleteEffects(EventState *state, int mask)
{
    if (state->events.size()) {
        if (!mask) {
            BattleUnit_DeleteAllEffects(state);
        } else {
            List<BattleEvent>::iterator it = state->events.begin();
            while (it != state->events.end()) {
                BattleEvent event = *it;
                int remove = 0;
                if ((mask & 1) && (event.flags & 1) && EffectSystem_IsAlive(event.object))
                    remove = 1;
                if ((mask & 4) && (event.flags & 4) && EffectSystem_IsAlive(event.object))
                    remove = 1;
                if ((mask & 8) && (event.flags & 8) && EffectSystem_IsAlive(event.object))
                    remove = 1;
                if ((mask & 0x100) && (event.flags & 0x100) && EffectSystem_IsAlive(event.object))
                    remove = 1;
                if (remove) {
                    Effect_Delete(event.object);
                    it = state->events.erase(it);
                } else {
                    it++;
                }
            }
        }
    }
}
