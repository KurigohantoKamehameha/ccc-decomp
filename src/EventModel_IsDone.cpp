#include "game/event_model.h"

struct S2;

struct S2 {
    int flags;
};

extern "C" int EventModel_IsDone(EventModel *p0)
{
    if (p0->state != 0x3) {
        return 0;
    }
    if ((((S2 *)p0->obj)->flags & 0x2) == 0) {
        return 0;
    }
    return 0x1;
}
