#include "game/event_model.h"
#include "game/event_model_funcs.h"
#include "game/if_model_funcs.h"
#include "game/mob_funcs.h"
#include "game/layout_funcs.h"

int EventModel_Play(EventModel *eventModel)
{
    IfModel_LoadAssets2(eventModel);
    int r1 = Mob_Play((Mob *)eventModel->obj, -1, 0, 0);
    eventModel->state = 0x3;
    return r1;
}
