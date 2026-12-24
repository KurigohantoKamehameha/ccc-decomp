#include "game/menu_indicator_funcs.h"
#include "game/mob_funcs.h"
#include "game/select_funcs.h"
#include "game/layout_funcs.h"

struct S1;

struct S1 {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x17];
    int mob;
};

extern "C" S1 *D_08A29524;

void Select_Close(void)
{
    if (!(D_08A29524 == 0)) {
        Mob_Delete((Mob *)D_08A29524->mob);
        MenuIndicator_Release((Layout *)((char *)D_08A29524 + 80));
        D_08A29524->done = 0x1;
        D_08A29524 = 0;
    }
    return;
}
