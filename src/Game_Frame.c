#include "game/pad.h"
#include "game/camera_globals.h"
#include "game/task_globals.h"
void Frame_Begin(void);
void GameFlow_UpdateCurrent(void);
int Gfx_GetLostFrames(void);
void Pad_Update(Pad *);
void Game_SetCatchUpStep(int);
void CharaPack_UpdateAll(void);
void Task_RunAll(void *, int);
void EffectSystem_Update(float);
void GfxCmd_ResetLists(void);
void Gfx_ClearLostFrames(void);
void GameCamera_ApplyViewport(void *, int);
void Game_FrameStub(void);
void Frame_End(void);

void Game_Frame(void)
{
    Frame_Begin();
    GameFlow_UpdateCurrent();
    if (Gfx_GetLostFrames() < 2) {
        Pad_Update(&g_Pad);
        Game_SetCatchUpStep(0);
        CharaPack_UpdateAll();
        Task_RunAll(g_RootTask, 0);
        EffectSystem_Update(1.0f);
    } else {
        int i;
        for (i = 0; i < 2; i++) {
            Pad_Update(&g_Pad);
            Game_SetCatchUpStep(1 - i);
            GfxCmd_ResetLists();
            CharaPack_UpdateAll();
            Task_RunAll(g_RootTask, 0);
        }
        EffectSystem_Update(2.0f);
        Gfx_ClearLostFrames();
    }
    if (g_Camera)
        GameCamera_ApplyViewport(g_Camera, 0);
    Task_RunAll(g_RootTask, 1);
    Game_FrameStub();
    Frame_End();
}
