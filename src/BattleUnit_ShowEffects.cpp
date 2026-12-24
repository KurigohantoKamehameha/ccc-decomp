#include "game/battle_events.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_system_funcs.h"

void BattleUnit_ShowEffects(EventState *state, int mask, int on)
{
    if (state->events.size()) {
        List<BattleEvent>::iterator it = state->events.begin();
        while (it != state->events.end()) {
            BattleEvent event = *it;
            int selected = 0;
            if (!mask) {
                selected = 1;
            } else {
                if ((mask & 1) && (event.flags & 1) && EffectSystem_IsAlive((int)event.object))
                    selected = 1;
                if ((mask & 4) && (event.flags & 4) && EffectSystem_IsAlive((int)event.object))
                    selected = 1;
                if ((mask & 8) && (event.flags & 8) && EffectSystem_IsAlive((int)event.object))
                    selected = 1;
                if ((mask & 0x100) && (event.flags & 0x100) && EffectSystem_IsAlive((int)event.object))
                    selected = 1;
            }
            if (selected)
                event.object->SetFlag10(on);
            ++it;
        }
    }
}
