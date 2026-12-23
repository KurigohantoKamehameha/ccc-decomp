#include "game/funcs.h"
#include "game/protos.h"
extern "C" {

typedef struct EventMgr {
    int f0;
    char pad4[0xDC - 4];
    unsigned char fDC;
    char padDD[0x1C0 - 0xDD];
    void *f1C0;
} EventMgr;
void EventRes_ReplacePak(void *, void *);
void func_088180B8(void);
void EventRes_ReleaseById(void *, int, int);
void Event_LoadPak(EventMgr *e, void *arg) {
    if (e->fDC != 0) {
        EventRes_ReplacePak(e->f1C0, arg);
        e->fDC = 0;
    } else {
        func_088180B8();
        EventRes_ReleaseById(e->f1C0, 0, 0);
        Event_ReleasePakById(e->f1C0, 0);
        Event_RequestPak(e->f1C0, arg, 0, 0, 0);
    }
    e->f0 = 1;
}

}
