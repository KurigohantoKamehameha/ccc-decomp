#include "game/task.h"
#include "game/dungeon_damage_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mob_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/chara_globals.h"
#include "game/dungeon_damage_globals.h"

struct C : Task {
    int pad48[2];

    struct E {
        int mob;
        int r[11];
    } e[5];
};

void DungeonDamage_Close(void)
{
    if (((C *)g_DungeonDamage)) {
        LayoutRes_Unload(0x3F);
        for (int i = 0; i < 5; i++)
            Mob_Delete((Mob *)((C *)g_DungeonDamage)->e[i].mob);
        TexBank_Free(0x3F);
        delete ((C *)g_DungeonDamage);
        g_DungeonDamage = 0;
    }
}
