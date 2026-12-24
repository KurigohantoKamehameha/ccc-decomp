#include "game/funcs.h"
#include "game/event_model.h"
extern "C" int IfModel_LoadAssets2();

extern "C" int EventModel_Play(EventModel *p0)
{
    IfModel_LoadAssets2();
    int r1 = Mob_Play(((int)p0->obj), -1, 0, 0);
    p0->state = 0x3;
    return r1;
}
