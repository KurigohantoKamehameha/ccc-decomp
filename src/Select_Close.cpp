#include "game/menu_indicator_funcs.h"
#include "game/mob_funcs.h"
#include "game/select_funcs.h"
#include "game/layout_funcs.h"
#include "game/select_globals.h"

struct S1;

struct S1 {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x17];
    int mob;
};

void Select_Close(void)
{
    if (!(((S1 *)D_08A29524) == 0)) {
        Mob_Delete((Mob *)((S1 *)D_08A29524)->mob);
        MenuIndicator_Release((Layout *)((char *)((S1 *)D_08A29524) + 80));
        ((S1 *)D_08A29524)->done = 0x1;
        D_08A29524 = 0;
    }
    return;
}
