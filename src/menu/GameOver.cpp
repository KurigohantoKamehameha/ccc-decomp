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
extern char s_interface_gameover_gov_00_txb[1], s_interface_gameover_gov_00_dat[1],
    s_interface_gameover_gov_loop_00_dat[1], s_interface_gameover_gov_mot_mob[1], s_interface_gameover_gov_bin[1],
    s_cgr_01[1], s_cgr_02[1], s_csr_00[1];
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
    g_GameOverScreen = (GameOver *)state;
    GameOver_SetupLayout((GameOver *)state);
    g_GameOverResult = 1;
}

struct B {
    char pad[0x44];
    virtual ~B();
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
    if (((C *)g_GameOverScreen)) {
        LayoutRes_Unload(0x3D);
        LayoutRes_Unload(0x3E);
        TexBank_Free(0x114);
        ResTable_Remove(0x1A);
        Mob_Delete((Mob *)((C *)g_GameOverScreen)->mob);
        Mob_Delete((Mob *)((C *)g_GameOverScreen)->loadMob);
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

void *GameOver_Ctor(GameOver *over)
{
    Task_Ctor((Task *)over, 0);
    over->vtable = &GameOver_vtable;
    PopupDialog_CtorEx((PopupDialog *)(void *)((char *)&over->dialog), 3, 1);
    FileBuf_Ctor((FileRef *)(void *)((char *)&over->text));
    over->mob = 0;
    over->flags = 0;
    over->step = 0;
    over->choice = 0;
    over->loadStep = 0;
    return over;
}

void GameOver_Dtor(GameOver *over, int f)
{
    if (over) {
        over->vtable = (void *)GameOver_vtable;
        FileBuf_Release((FileBuffer *)&over->text);
        FileBuf_Dtor((int)((char *)&over->text), 2);
        PopupDialog_Dtor(&over->dialog, 2);
        Task_Dtor((Task *)over, 0);
        if (f & 1)
            Mem_Free(over);
    }
}

void GameOver_SetupLayout(GameOver *gameOver)
{
    FileBuf_Load(&gameOver->text, (int)s_interface_gameover_gov_bin);
    gameOver->mob = Mob_CreateOrFail(1, (Script *)LayoutRes_Get(0x3D, 1), -1, 0, 0);
    gameOver->mob->packs[0] = 0x1A;
    int part = Mob_FindPart((Script *)gameOver->mob->layout, s_cgr_01);
    Mob_SetPartPriority((Script *)gameOver->mob->layout, part, 0xE);
    part = Mob_FindPart((Script *)gameOver->mob->layout, s_cgr_02);
    Mob_SetPartPriority((Script *)gameOver->mob->layout, part, 0xE);
    gameOver->loadMob = Mob_CreateOrFail(1, (Script *)LayoutRes_Get(0x3E, 1), -1, 0, 0);
    gameOver->loadMob->packs[0] = 0x1A;
    gameOver->step = 0;
    gameOver->state = 0;
    part = Mob_FindPart((Script *)gameOver->loadMob->layout, s_csr_00);
    if (part != -1) {
        Mob_SetPartFrame((Script *)gameOver->loadMob->layout, part, 0x134);
        Mob_SetPartImage((Script *)gameOver->loadMob->layout, part, 0, 0x134000F);
    }
    Task_AddChild((Task *)g_RootTask, (Task *)gameOver);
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
    if (((Task *)g_GameOver)) {
        delete ((Task *)g_GameOver);
        g_GameOver = 0;
    }
}

void GameOver_Open(void)
{
    if (g_GameOver)
        GameOver_RequestPack();
}

int GameOver_UpdateOpen(int arg0, int arg1, int arg2, int arg3)
{
    if (g_GameOver)
        return GameOver_LoadIfReady(g_GameOver);
    return 0;
}

void GameOver_Close(int arg0, int arg1, int arg2, int arg3)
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
    int r0 = GameOver_IsDone();
    if (r0 == 0) {
        return;
    }
    int r1 = (int)GameFlow_Get();
    GameFlow_RequestNext((GameFlow *)r1);
}

void GameOver_Draw(void)
{
}

void GameOver_RequestPack(void)
{
    Pak_Request((const char *)("pack/gameover"), 0, -1, 0, 0);
}

int GameOver_LoadIfReady(void *arg0)
{
    int r0 = Pak_PendingCount();
    if (r0 != 0) {
        return 0;
    }
    GameOver_LoadAssets();
    return 0x1;
}

void GameOver_ReleasePack(void)
{
    GameOver_Unload();
    Pak_Release((int)("pack/gameover.pak"));
}

int GameOver_IsReleased(void *arg0)
{
    return 1;
}
