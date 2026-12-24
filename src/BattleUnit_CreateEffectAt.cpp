#include "game/battle_events.h"

extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"

void BattleUnit_CreateEffectAt(EventState *state, int id, int, int flags, float x, float y, float z)
{
    if (state->events.size() >= 20 && id != -1) {
        List<BattleEvent>::iterator it = state->events.begin();
        BattleEvent oldest = *it;
        Effect_Delete((Effect *)oldest.object);
        state->events.erase(it);
    }
    BattleObject *object = 0;
    if (id != -1)
        object = (BattleObject *)EffectSystem_Create(id, 1);
    if (object) {
        object->bone = -1;
        object->target = 0;
        object->x = x;
        object->y = y;
        object->z = z;
        BattleEvent event;
        event.object = object;
        event.owner = state;
        if (state->kind == 31 || state->kind == 32)
            event.flags |= 1;
        Battle *battle = Battle_Get();
        if (battle) {
            int *actions = battle->actions;
            int action = actions[battle->actionIdx];
            if (action == 9 || action == 10) {
                if ((action == 9 && state->side != 0) || (action == 10 && state->side != 1))
                    event.flags |= 8;
            }
        }
        event.flags |= flags;
        event.soundHandle = -1;
        state->events.push_back(event);
    }
}
}
