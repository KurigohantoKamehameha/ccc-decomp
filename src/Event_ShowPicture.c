#include "game/funcs.h"
#include "game/protos.h"
typedef struct Slot { int id; char pad4[0xC]; char f10[0x44 - 0x10]; unsigned int flags; } Slot;
typedef struct Ev { int busy; char pad4[0x1C0 - 4]; void *res; } Ev;
extern unsigned int D_089BB8A4;
int EventRes_GetCount(void *res, int a);
Slot *EventRes_GetPicture(void *res, int i);
void Event_ShowPicture(Ev *e, int id)
{
    if (EventRes_GetCount(e->res, 2) > 0) {
        int i;
        for (i = 0; i < 10; i++) {
            Slot *sl0 = EventRes_GetPicture(e->res, i);
            if (sl0->id == id && sl0->id >= 0) {
                Surface_SetResource(EventRes_GetPicture(e->res, i)->f10, id << 16);
                { Slot *sl = EventRes_GetPicture(e->res, i); sl->flags &= ~D_089BB8A4; }
                break;
            }
        }
    }
}
