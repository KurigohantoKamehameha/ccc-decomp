#include "game/task.h"
#include "game/dungeon_hud_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/chara_globals.h"
#include "game/dungeon_hud_globals.h"

struct C : Task {
    int statusMob;
    int logMob;

    struct E {
        int pad[2];
        int pad8;
        int r[9];
    } e[5];
};

void DungeonHud_Close(void)
{
    if (((C *)g_DungeonHud)) {
        LayoutRes_Unload(0x29);
        LayoutRes_Unload(0x2A);
        TexBank_Free(0x19);
        TexBank_Free(0x1C);
        TexBank_Free(0x116);
        ResTable_Remove(0x14);
        Mob_Delete((Mob *)((C *)g_DungeonHud)->statusMob);
        Mob_Delete((Mob *)((C *)g_DungeonHud)->logMob);
        delete ((C *)g_DungeonHud);
        g_DungeonHud = 0;
    }
}
