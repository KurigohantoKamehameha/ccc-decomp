#include "game/game_over_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/layout_funcs.h"

extern "C" {
extern char s_interface_gameover_gov_00_txb[1];
extern char s_interface_gameover_gov_00_dat[1];
extern char s_interface_gameover_gov_loop_00_dat[1];
extern char s_interface_gameover_gov_mot_mob[1];
extern void *g_GameOverScreen;
extern int g_GameOverResult;

void GameOver_LoadAssets(void)
{
    void *layout;
    void *state;
    void *memory;
    float position[4];

    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;

    TexBank_Load(s_interface_gameover_gov_00_txb, 0x114, 0);
    LayoutRes_Load(s_interface_gameover_gov_00_dat, 0x3D, (void *)1);
    LayoutRes_Load(s_interface_gameover_gov_loop_00_dat, 0x3E, (void *)1);
    ResTable_Add(s_interface_gameover_gov_mot_mob, 0x1A);

    layout = (void *)LayoutRes_Get(0x3D, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = (void *)LayoutRes_Get(0x3D, 1);
    Mob_SetFrame((Script *)layout, 0x114);
    layout = (void *)LayoutRes_Get(0x3D, 1);
    Mob_SetPriority((Script *)layout, 0xB);

    layout = (void *)LayoutRes_Get(0x3E, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = (void *)LayoutRes_Get(0x3E, 1);
    Mob_SetFrame((Script *)layout, 0x114);
    layout = (void *)LayoutRes_Get(0x3E, 1);
    Mob_SetPriority((Script *)layout, 0xB);

    state = 0;
    memory = Mem_New(0x1B0);
    if (memory != 0) {
        GameOver_Ctor((GameOver *)memory);
        state = memory;
    }
    g_GameOverScreen = state;
    GameOver_SetupLayout((int)state);
    g_GameOverResult = 1;
}
}
