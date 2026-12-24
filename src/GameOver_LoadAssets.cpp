#include "game/funcs.h"
#include "game/protos.h"

extern "C" {
extern char s_interface_gameover_gov_00_txb[1];
extern char s_interface_gameover_gov_00_dat[1];
extern char s_interface_gameover_gov_loop_00_dat[1];
extern char s_interface_gameover_gov_mot_mob[1];
extern void *g_GameOverScreen;
extern int g_GameOverResult;

extern void GameOver_Ctor(void *state);
extern void GameOver_SetupLayout(void *state);
extern void Mob_SetPriority(void *layout, int id);
extern void Mob_MoveRootParts(void *layout, const float *position);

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
    Mob_MoveRootParts(layout, position);
    layout = (void *)LayoutRes_Get(0x3D, 1);
    Mob_SetFrame(layout, 0x114);
    layout = (void *)LayoutRes_Get(0x3D, 1);
    Mob_SetPriority(layout, 0xB);

    layout = (void *)LayoutRes_Get(0x3E, 1);
    Mob_MoveRootParts(layout, position);
    layout = (void *)LayoutRes_Get(0x3E, 1);
    Mob_SetFrame(layout, 0x114);
    layout = (void *)LayoutRes_Get(0x3E, 1);
    Mob_SetPriority(layout, 0xB);

    state = 0;
    memory = Mem_New(0x1B0);
    if (memory != 0) {
        GameOver_Ctor(memory);
        state = memory;
    }
    g_GameOverScreen = state;
    GameOver_SetupLayout(state);
    g_GameOverResult = 1;
}
}
