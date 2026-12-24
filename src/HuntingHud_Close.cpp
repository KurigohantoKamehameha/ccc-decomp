#include "game/task.h"
#include "game/hunting_hud_funcs.h"
#include "game/tex_bank_funcs.h"

struct C : Task {
    int f48;
};

extern "C" C *g_HuntingHud;

void HuntingHud_Close(void)
{
    if (g_HuntingHud) {
        TexBank_Free(0x100);
        delete g_HuntingHud;
        g_HuntingHud = 0;
    }
}
