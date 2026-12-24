#include "game/screen_state.h"
#include "game/state_prop.h"
#include "game/item_menu_funcs.h"
#include "game/layout_funcs.h"

struct S {
    char pad[0x50];
    char m50[(0xB0) + 2444];
    char m100[0x10];
    int st;
};

extern "C" const ScreenStateFunc ItemMenu_Unload_method;

void ItemMenu_UpdateClose(void *sArg)
{
    S *s = (S *)sArg;
    switch (s->st) {
    case 0:
        Layout_PlayMotion((Layout *)s->m50, 1, 1, 0);
        ItemMenu_SetPhase((ScreenState *)s->m100, 1);
        break;
    case 1:
        if (Layout_IsMotionStop((Layout *)s->m50))
            ItemMenu_SetState((ScreenState *)s->m100, ItemMenu_Unload_method, false);
        break;
    }
}
