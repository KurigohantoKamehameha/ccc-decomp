#include "game/dungeon_hud_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"
#include "game/dungeon_hud_globals.h"

extern "C" {
extern char D_089BBC88[1];
extern char D_089BBCA4[1];
extern char D_089BBCC4[1];
extern char D_089BBCE4[1];
extern char D_089BBD08[1];
extern char D_089BBD2C[1];

void DungeonHud_Open(void)
{
    void *layout;
    void *hud;
    void *memory;
    float position[4];

    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;

    TexBank_Load(D_089BBC88, 0x19, 0);
    TexBank_Load(D_089BBCA4, 0x1C, 0);
    TexBank_Load(D_089BBCC4, 0x116, 0);
    LayoutRes_Load(D_089BBCE4, 0x29, (void *)1);
    LayoutRes_Load(D_089BBD08, 0x2A, (void *)1);
    ResTable_Add(D_089BBD2C, 0x14);

    layout = (void *)LayoutRes_Get(0x29, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = (void *)LayoutRes_Get(0x29, 1);
    Mob_SetFrame((Script *)layout, 0x19);
    layout = (void *)LayoutRes_Get(0x29, 1);
    Mob_SetPriority((Script *)layout, 6);

    layout = (void *)LayoutRes_Get(0x2A, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = (void *)LayoutRes_Get(0x2A, 1);
    Mob_SetFrame((Script *)layout, 0x19);
    layout = (void *)LayoutRes_Get(0x2A, 1);
    Mob_SetPriority((Script *)layout, 5);

    hud = 0;
    memory = Mem_New(0x2740);
    if (memory != 0) {
        DungeonHud_Ctor(memory);
        hud = memory;
    }
    g_DungeonHud = (DungeonHud *)hud;
    DungeonHud_SetupLayout(hud);
}
}
