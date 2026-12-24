#include "game/battle_events.h"

extern "C" {
#include "game/battle.h"
void Effect_Delete(BattleObject *);
BattleObject *EffectSystem_Create(int, int);

int BattleUnit_PlaceEffect(EventState *, BattleObject *, int, int, int);
extern unsigned short g_EffectCallbackAfterFlag;
int EffectBone_MoveParticles(void *);
int EffectBone_FollowActor(void *);
int EffectBone_Follow(void *);
int EffectBone_Place(void *);

void BattleUnit_CreateEffect(EventState *state, int id, int slot, int target, int mode, int flags)
{
    if (state->events.size() >= 20 && id != -1) {
        List<BattleEvent>::iterator it = state->events.begin();
        BattleEvent oldest = *it;
        Effect_Delete(oldest.object);
        state->events.erase(it);
    }
    BattleObject *object = 0;
    if (id != -1)
        object = EffectSystem_Create(id, 1);
    if (object) {
        object->bone = slot;
        object->target = state->id;
        BattleEvent event;
        event.object = object;
        event.bone = slot;
        event.owner = state;
        if (state->kind == 31 || state->kind == 32)
            event.flags |= 1;
        if (mode == 1) {
            event.flags |= 2;
        } else if (mode == 2) {
            event.flags |= 0x10;
            object->callbackFlags |= g_EffectCallbackAfterFlag;
            object->callback = EffectBone_MoveParticles;
            object->updateArg = 0;
        } else if (mode == 3) {
            event.flags |= 0x20;
            object->callback = EffectBone_FollowActor;
            object->updateArg = 0;
        } else if (mode == 4) {
            event.flags |= 0x40;
            object->callback = EffectBone_Follow;
            object->updateArg = 0;
        } else if (mode == 5) {
            event.flags |= 0x80;
            object->callback = EffectBone_Place;
            object->updateArg = 0;
        }
        Battle *battle = Battle_Get();
        object = event.object;
        if (battle) {
            int *actions = battle->actions;
            int action = actions[battle->actionIdx];
            if (action == 9 || action == 10) {
                if ((action == 9 && state->side != 0) || (action == 10 && state->side != 1))
                    event.flags |= 8;
            }
        }
        event.flags |= flags;
        event.soundHandle = BattleUnit_PlaceEffect(state, object, slot, target, -1);
        state->events.push_back(event);
    } else if (target != -1) {
        BattleUnit_PlaceEffect(state, 0, slot, target, -1);
    }
}
}
