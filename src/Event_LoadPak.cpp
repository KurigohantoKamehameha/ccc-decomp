#include "game/funcs.h"
#include "game/protos.h"
#include "game/event.h"
extern "C" {


void EventRes_ReplacePak(void *, void *);
void func_088180B8(void);
void EventRes_ReleaseById(void *, int, int);
void Event_LoadPak(Event *e, void *arg) {
    if (e->fDC != 0) {
        EventRes_ReplacePak(e->res, arg);
        e->fDC = 0;
    } else {
        func_088180B8();
        EventRes_ReleaseById(e->res, 0, 0);
        EventRes_ReleasePakById(e->res, 0);
        EventRes_RequestPak(e->res, arg, 0, 0, 0);
    }
    e->busy = 1;
}

}
