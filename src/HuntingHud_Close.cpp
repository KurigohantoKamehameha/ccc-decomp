#include "game/task.h"
#include "game/hunting_hud_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/hunting_hud_globals.h"

struct C : Task {
    int f48;
};

void HuntingHud_Close(void)
{
    if (((C *)g_HuntingHud)) {
        TexBank_Free(0x100);
        delete ((C *)g_HuntingHud);
        g_HuntingHud = 0;
    }
}
