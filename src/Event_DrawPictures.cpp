#include "game/event.h"

extern "C" {
struct E {
    int k;
    int a[3];
    float surface[0x15];
    unsigned char negatePriority;
};

int EventRes_GetCount(void *, int);
struct E *EventRes_GetPicture(void *, int);
void Surface_NegatePriority(float *);
void Surface_Draw(float *);
void Surface_RestorePriority(float *);

void Event_DrawPictures(struct Event *o)
{
    int i;
    if (EventRes_GetCount(o->res, 2) > 0) {
        for (i = 0; i < EventRes_GetCount(o->res, 2); i++) {
            struct E *e = EventRes_GetPicture(o->res, i);
            if (e && e->k >= 0) {
                if (e->negatePriority)
                    Surface_NegatePriority(e->surface);
                Surface_Draw(e->surface);
                if (e->negatePriority)
                    Surface_RestorePriority(e->surface);
            }
        }
    }
}
}
