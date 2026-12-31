#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/game_over.h"
#include "game/chara_globals.h"
#include "game/file_buf_funcs.h"
#include "game/game_flow_funcs.h"
#include "game/game_over_funcs.h"
#include "game/game_over_globals.h"
#include "game/game_over_scene_funcs.h"
#include "game/game_ui_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob_funcs.h"
#include "game/pak_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/scenes.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char s_interface_gameover_gov_00_txb[UNSIZED], s_interface_gameover_gov_00_dat[UNSIZED],
    s_interface_gameover_gov_loop_00_dat[UNSIZED], s_interface_gameover_gov_mot_mob[UNSIZED],
    s_interface_gameover_gov_bin[UNSIZED], s_cgr_01[UNSIZED], s_cgr_02[UNSIZED], s_csr_00[UNSIZED];
}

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
    LayoutRes_Load(s_interface_gameover_gov_00_dat, 0x3D, (int)1);
    LayoutRes_Load(s_interface_gameover_gov_loop_00_dat, 0x3E, (int)1);
    ResTable_Add(s_interface_gameover_gov_mot_mob, 0x1A);

    layout = LayoutRes_Get(0x3D, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = LayoutRes_Get(0x3D, 1);
    Mob_SetFrame((Script *)layout, 0x114);
    layout = LayoutRes_Get(0x3D, 1);
    Mob_SetPriority((Script *)layout, 0xB);

    layout = LayoutRes_Get(0x3E, 1);
    Mob_MoveRootParts((Script *)layout, (const Vec3A *)position);
    layout = LayoutRes_Get(0x3E, 1);
    Mob_SetFrame((Script *)layout, 0x114);
    layout = LayoutRes_Get(0x3E, 1);
    Mob_SetPriority((Script *)layout, 0xB);

    state = 0;
    memory = Mem_New(0x1B0);
    if (memory != 0) {
        GameOver_Ctor((GameOver *)memory);
        state = memory;
    }
    g_GameOverScreen = (GameOver *)state;
    GameOver_SetupLayout((GameOver *)state);
    g_GameOverResult = 1;
}

struct B {
    char pad[0x44];
    VTABLE
    VIRTUAL_DTOR(B);
};

struct C : B {
    int mob;
    int loadMob;

    struct E {
        int pad[2];
        int f50;
        int r[9];
    } e[5];
};

void GameOver_Unload(void)
{
    if (g_GameOverScreen) {
        LayoutRes_Unload(0x3D);
        LayoutRes_Unload(0x3E);
        TexBank_Free(0x114);
        ResTable_Remove(0x1A);
        Mob_Delete(g_GameOverScreen->mob);
        Mob_Delete(g_GameOverScreen->loadMob);
        delete ((C *)g_GameOverScreen);
        g_GameOverScreen = 0;
        GameUi_SetNamePlateLayer(-1);
        GameUi_SetDialogTextLayer(-1);
        GameUi_SetDialogFrameLayer(-1);
    }
}

int GameOver_IsDone(void)
{
    if (g_GameOverScreen == 0) {
        return 0;
    }
    return (g_GameOverScreen->flags & 1);
}

int GameOver_GetResult(void)
{
    return g_GameOverResult;
}

void *GameOver_Ctor(GameOver *gameOver)
{
    Task_Ctor((Task *)gameOver, 0);
    gameOver->vtable = &GameOver_vtable;
    PopupDialog_CtorEx(&gameOver->dialog, 3, 1);
    FileBuf_Ctor(&gameOver->text);
    gameOver->mob = 0;
    gameOver->flags = 0;
    gameOver->step = 0;
    gameOver->choice = 0;
    gameOver->loadStep = 0;
    return gameOver;
}

void GameOver_Dtor(GameOver *gameOver, int flags)
{
    if (gameOver) {
        gameOver->vtable = GameOver_vtable;
        FileBuf_Release((FileBuffer *)&gameOver->text);
        FileBuf_Dtor((Addr)&gameOver->text, 2);
        PopupDialog_Dtor(&gameOver->dialog, 2);
        Task_Dtor((Task *)gameOver, 0);
        if (flags & 1)
            Mem_Free(gameOver);
    }
}

void GameOver_SetupLayout(GameOver *gameOver)
{
    FileBuf_Load(&gameOver->text, (Addr)s_interface_gameover_gov_bin);
    gameOver->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x3D, 1), -1, 0, 0);
    gameOver->mob->packs[0] = 0x1A;
    int part = Mob_FindPart(gameOver->mob->layout, s_cgr_01);
    Mob_SetPartPriority(gameOver->mob->layout, part, 0xE);
    part = Mob_FindPart(gameOver->mob->layout, s_cgr_02);
    Mob_SetPartPriority(gameOver->mob->layout, part, 0xE);
    gameOver->loadMob = Mob_CreateOrFail(1, LayoutRes_Get(0x3E, 1), -1, 0, 0);
    gameOver->loadMob->packs[0] = 0x1A;
    gameOver->step = 0;
    gameOver->state = 0;
    part = Mob_FindPart(gameOver->loadMob->layout, s_csr_00);
    if (part != -1) {
        Mob_SetPartFrame(gameOver->loadMob->layout, part, 0x134);
        Mob_SetPartImage(gameOver->loadMob->layout, part, 0, 0x134000F);
    }
    Task_AddChild(g_RootTask, (Task *)gameOver);
    Task_SetPriority((Task *)gameOver, 7);
}

bool GameOver_Create(void)
{
    if (!g_GameOver) {
        struct GameOverScene *gameOver = 0;
        struct GameOverScene *gameOverScene = (struct GameOverScene *)Mem_New(0x48);
        if (gameOverScene) {
            GameOverScene_Ctor(gameOverScene);
            gameOver = gameOverScene;
        }
        g_GameOver = gameOver;
    }
    return g_GameOver != 0;
}

void GameOver_Destroy(void)
{
    if (g_GameOver) {
        delete ((Task *)g_GameOver);
        g_GameOver = 0;
    }
}

void GameOver_Open(void)
{
    if (g_GameOver)
        GameOver_RequestPack();
}

int GameOver_UpdateOpen(int unused, int unused2, int unused3, int unused4)
{
    if (g_GameOver)
        return GameOver_LoadIfReady(g_GameOver);
    return 0;
}

void GameOver_Close(int unused, int unused2, int unused3, int unused4)
{
    if (g_GameOver)
        GameOver_ReleasePack();
}

int GameOver_UpdateClose(void)
{
    if (g_GameOver)
        return GameOver_IsReleased(g_GameOver);
    return 0;
}

void GameOver_Update(void)
{
    int isDone = GameOver_IsDone();
    if (isDone == 0) {
        return;
    }
    Addr flow = (Addr)GameFlow_Get();
    GameFlow_RequestNext((GameFlow *)flow);
}

void GameOver_Draw(void)
{
}

void GameOver_RequestPack(void)
{
    Pak_Request("pack/gameover", 0, -1, 0, 0);
}

int GameOver_LoadIfReady(void *unused)
{
    int pending = Pak_PendingCount();
    if (pending != 0) {
        return 0;
    }
    GameOver_LoadAssets();
    return 0x1;
}

void GameOver_ReleasePack(void)
{
    GameOver_Unload();
    Pak_Release((Addr)("pack/gameover.pak"));
}

int GameOver_IsReleased(void *unused)
{
    return 1;
}
