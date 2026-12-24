#include "game/funcs.h"
#include "game/save.h"
#include "game/screen_buffers.h"

extern "C" {
extern unsigned char g_EffectsBeforeUi;
extern unsigned char g_FrameInterval;
extern void *g_SystemDialog;
extern void EffectSystem_DrawFront(void);
extern void EffectSystem_DrawBack(void);
extern void EffectSystem_DrawOverlay(void);
extern void BgField_DrawCurrentFrontModels(void);
extern void ScreenFx_Ctor(ScreenBuffers *);
extern void ScreenFx_Begin(ScreenBuffers *);
extern void ScreenFx_DrawBloom(ScreenBuffers *, int, int, int);
extern void ScreenFx_DrawZoom(ScreenBuffers *, int, float);
extern void ScreenFx_DrawShifted(ScreenBuffers *, int, int);
extern void ScreenFx_End(ScreenBuffers *);
extern void ScreenFilter_Draw(int);
extern void GfxCmd_FlushFront(void);
extern void ScreenBreak_Draw(void);
extern void Gfx_FinishList(void);
extern void Battle_HandleSuspend(void);
extern void SystemDialog_UpdateDialogs(void *);
extern void *InstallTask_Get(void);
extern void InstallTask_UpdateDialog(void *);
extern void Gfx_SwapBuffers(void);

void Frame_End(void)
{
    Gfx_FlushDisplayLists();
    EffectSystem_DrawFront();
    if (g_EffectsBeforeUi) {
        EffectSystem_DrawBack();
        EffectSystem_DrawOverlay();
    }
    BgField_DrawCurrentFrontModels();
    if (g_GameState.screenParams[0] | g_GameState.screenParams[4] | g_GameState.screenParams[7]) {
        ScreenBuffers fx;
        ScreenFx_Ctor(&fx);
        ScreenFx_Begin(&fx);
        if (g_GameState.screenParams[0])
            ScreenFx_DrawBloom(
                &fx, g_GameState.screenParams[1], g_GameState.screenParams[2], g_GameState.screenParams[3]);
        if (g_GameState.screenParams[4])
            ScreenFx_DrawZoom(&fx, g_GameState.screenParams[6], (float)g_GameState.screenParams[5]);
        if (g_GameState.screenParams[7])
            ScreenFx_DrawShifted(&fx, g_GameState.screenParams[8], g_GameState.screenParams[9]);
        ScreenFx_End(&fx);
    }
    ScreenFilter_Draw(0);
    GfxCmd_FlushFront();
    if (!g_EffectsBeforeUi)
        EffectSystem_DrawBack();
    ScreenBreak_Draw();
    Gfx_FinishList();
    Battle_HandleSuspend();
    Gfx_WaitVblank(g_FrameInterval);
    SystemDialog_UpdateDialogs(g_SystemDialog);
    {
        void *p = InstallTask_Get();
        if (p)
            InstallTask_UpdateDialog(p);
    }
    Gfx_SwapBuffers();
}
}
