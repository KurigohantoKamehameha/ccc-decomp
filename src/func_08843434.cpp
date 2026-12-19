#include "game/battle_events.h"

extern "C" void func_08954C00(BattleObject *);
extern "C" void func_0884294C(EventState *);

extern "C" void func_08843434(EventState *state, int mask)
{
    if (state->events.size()) {
        if (!mask) {
            func_0884294C(state);
        } else {
            List<BattleEvent>::iterator it = state->events.begin();
            while (it != state->events.end()) {
                BattleEvent event = *it;
                int remove = 0;
                if ((mask & 1) && (event.flags & 1) && func_08956840(event.object)) remove = 1;
                if ((mask & 4) && (event.flags & 4) && func_08956840(event.object)) remove = 1;
                if ((mask & 8) && (event.flags & 8) && func_08956840(event.object)) remove = 1;
                if ((mask & 0x100) && (event.flags & 0x100) && func_08956840(event.object)) remove = 1;
                if (remove) {
                    func_08954C00(event.object);
                    it = state->events.erase(it);
                } else {
                    it++;
                }
            }
        }
    }
}
