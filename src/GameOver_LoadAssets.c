#include "game/funcs.h"
#include "game/protos.h"
extern char D_089B62B0[1];
extern char D_089B62D0[1];
extern char D_089B62F0[1];
extern char D_089B6314[1];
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

    TexBank_Load(D_089B62B0, 0x114, 0);
    LayoutRes_Load(D_089B62D0, 0x3D, (void *)1);
    LayoutRes_Load(D_089B62F0, 0x3E, (void *)1);
    ResTable_Add(D_089B6314, 0x1A);

    layout = LayoutRes_Get(0x3D, 1);
    Mob_MoveRootParts(layout, position);
    layout = LayoutRes_Get(0x3D, 1);
    Mob_SetFrame(layout, 0x114);
    layout = LayoutRes_Get(0x3D, 1);
    Mob_SetPriority(layout, 0xB);

    layout = LayoutRes_Get(0x3E, 1);
    Mob_MoveRootParts(layout, position);
    layout = LayoutRes_Get(0x3E, 1);
    Mob_SetFrame(layout, 0x114);
    layout = LayoutRes_Get(0x3E, 1);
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
