#include "game/event.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/surface_funcs.h"

extern "C" {
struct E {
    int k;
    int a[3];
    float surface[0x15];
    unsigned char negatePriority;
};

void Event_DrawPictures(Event *o)
{
    int i;
    if (EventRes_GetCount(o->res, 2) > 0) {
        for (i = 0; i < EventRes_GetCount(o->res, 2); i++) {
            struct E *e = (E *)EventRes_GetPicture((int)o->res, i);
            if (e && e->k >= 0) {
                if (e->negatePriority)
                    Surface_NegatePriority((Surface *)e->surface);
                Surface_Draw((Surface *)e->surface);
                if (e->negatePriority)
                    Surface_RestorePriority((Surface *)e->surface);
            }
        }
    }
}
}
