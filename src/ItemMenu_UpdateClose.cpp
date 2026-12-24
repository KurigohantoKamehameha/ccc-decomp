#include "game/funcs.h"
#include "game/protos.h"
#include "game/state_prop.h"

struct S {
    char pad[0x50];
    char m50[(0xB0) + 2444];
    char m100[0x10];
    int st;
};

extern "C" MethodPtr ItemMenu_Unload_method;
extern "C" void ItemMenu_SetPhase(void *, int);
extern "C" void ItemMenu_SetState(void *, const MethodPtr *, bool);

extern "C" void ItemMenu_UpdateClose(void *sArg)
{
    S *s = (S *)sArg;
    switch (s->st) {
    case 0:
        Layout_PlayMotion(s->m50, 1, 1, 0);
        ItemMenu_SetPhase(s->m100, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(s->m50))
            ItemMenu_SetState(s->m100, &ItemMenu_Unload_method, false);
        break;
    }
}
