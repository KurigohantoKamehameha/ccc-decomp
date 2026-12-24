#include "game/screen_state.h"
#include "game/layout_funcs.h"
#include "game/status_menu_funcs.h"

extern "C" {
typedef struct O {
    char pad[0x50];
    Layout l;
    char pad2[0xF8C - 0x50 - sizeof(Layout)];
    char state[0x10];
    int phase;
    int fFA0;
    int page;
} O;

extern const ScreenStateFunc StatusMenu_Unload_method;

void StatusMenu_UpdateClose(void *oArg)
{
    O *o = (O *)oArg;
    switch (o->phase) {
    case 0: {
        int m = 6;
        if (o->page == 0)
            m = 5;
        Layout_PlayMotion(&o->l, m, 0, 0);
    }
        StatusMenu_SetPhase((ScreenState *)o->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&o->l))
            StatusMenu_SetState((ScreenState *)o->state, StatusMenu_Unload_method, 0);
        break;
    }
}
}
