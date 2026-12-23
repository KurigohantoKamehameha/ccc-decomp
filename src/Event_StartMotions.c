#include "game/event.h"

typedef struct E { int id; int a; int b; } E;

int EventRes_GetMotionStartCount(void *);
E *EventRes_GetMotionStart(void *, int);
void EventRes_ClearMotionStarts(void *);
int Actor_FindById(int);
void Actor_PlayMotion(int, int, int, float);
void Event_StartMotions(Event *x)
{
    int i;
    if (EventRes_GetMotionStartCount(x->res) > 0) {
        for (i = 0; i < EventRes_GetMotionStartCount(x->res); i++) {
            E *e = EventRes_GetMotionStart(x->res, i);
            int h;
            if (e->id < 0) continue;
            h = Actor_FindById(e->id);
            if (h == 0) continue;
            Actor_PlayMotion(h, e->a, e->b, 0.0f);
        }
        EventRes_ClearMotionStarts(x->res);
    }
}
