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
extern char D_08A210E0[];
extern int Pak_PendingCount();
extern char D_08A210F0[];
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
    GameOver_SetupLayout((int)state);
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

void GameOver_SetupLayout(int param_1)
{
    unsigned int uVar1;
    unsigned int *puVar2;
    int iVar3;

    FileBuf_Load((FileRef *)(void *)(param_1 + 0x1a0), (int)s_interface_gameover_gov_bin);
    uVar1 = (unsigned int)LayoutRes_Get(0x3d, 1);
    puVar2 = (unsigned int *)Mob_CreateOrFail(1, (Script *)uVar1, -1, 0, 0);
    *(unsigned int **)(param_1 + 0x48) = puVar2;
    *(unsigned int *)puVar2[7] = 0x1a;
    iVar3 = Mob_FindPart((Script *)(*(int *)(*(int *)(param_1 + 0x48) + 4)), s_cgr_01);
    Mob_SetPartPriority((Script *)(*(void **)(*(int *)(param_1 + 0x48) + 4)), iVar3, 0xe);
    iVar3 = Mob_FindPart((Script *)(*(int *)(*(int *)(param_1 + 0x48) + 4)), s_cgr_02);
    Mob_SetPartPriority((Script *)(*(void **)(*(int *)(param_1 + 0x48) + 4)), iVar3, 0xe);
    uVar1 = (unsigned int)LayoutRes_Get(0x3e, 1);
    puVar2 = (unsigned int *)Mob_CreateOrFail(1, (Script *)uVar1, -1, 0, 0);
    *(unsigned int **)(param_1 + 0x4c) = puVar2;
    *(unsigned int *)puVar2[7] = 0x1a;
    *(unsigned int *)(param_1 + 0x54) = 0;
    *(unsigned int *)(param_1 + 0x5c) = 0;
    iVar3 = Mob_FindPart((Script *)(*(int *)(*(int *)(param_1 + 0x4c) + 4)), s_csr_00);
    if (iVar3 != -1) {
        Mob_SetPartFrame((Script *)(*(void **)(*(int *)(param_1 + 0x4c) + 4)), iVar3, 0x134);
        Mob_SetPartImage((Script *)(*(void **)(*(int *)(param_1 + 0x4c) + 4)), iVar3, 0, 0x134000f);
    }
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 7);
    return;
}

bool GameOver_Create(void)
{
    if (!g_GameOver) {
        struct GameOverScene *r = 0;
        struct GameOverScene *p = (struct GameOverScene *)Mem_New(0x48);
        if (p) {
            GameOverScene_Ctor(p);
            r = p;
        }
        g_GameOver = r;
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
    return;
}

void GameOver_Draw(void)
{
}

void GameOver_RequestPack(void)
{
    Pak_Request((const char *)(&D_08A210E0), 0, -1, 0, 0);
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
    Pak_Release((int)(&D_08A210F0));
}

int GameOver_IsReleased(void *arg0)
{
    return 1;
}
