#include "game/funcs.h"
#include "game/save.h"
typedef struct Fx { int d[6]; } Fx;
extern unsigned char g_EffectsBeforeUi;
extern unsigned char g_FrameInterval;
extern void *g_SystemDialog;
extern void EffectSystem_DrawFront(void);
extern void EffectSystem_DrawBack(void);
extern void EffectSystem_DrawOverlay(void);
extern void BgField_DrawCurrentModelShadows(void);
extern void ScreenFx_Ctor(Fx *);
extern void ScreenFx_Begin(Fx *);
extern void ScreenFx_DrawBloom(Fx *, int, int, int);
extern void ScreenFx_DrawZoom(Fx *, int, float);
extern void ScreenFx_DrawShifted(Fx *, int, int);
extern void ScreenFx_End(Fx *);
extern void ScreenFilter_Draw(int);
extern void GfxCmd_FlushFront(void);
extern void ScreenBreak_Draw(void);
extern void Gfx_FinishList(void);
extern void func_0883FCB0(void);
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
    BgField_DrawCurrentModelShadows();
    if (g_GameState.ev[0] | g_GameState.ev[4] | g_GameState.ev[7]) {
        Fx fx;
        ScreenFx_Ctor(&fx);
        ScreenFx_Begin(&fx);
        if (g_GameState.ev[0])
            ScreenFx_DrawBloom(&fx, g_GameState.ev[1], g_GameState.ev[2], g_GameState.ev[3]);
        if (g_GameState.ev[4])
            ScreenFx_DrawZoom(&fx, g_GameState.ev[6], (float)g_GameState.ev[5]);
        if (g_GameState.ev[7])
            ScreenFx_DrawShifted(&fx, g_GameState.ev[8], g_GameState.ev[9]);
        ScreenFx_End(&fx);
    }
    ScreenFilter_Draw(0);
    GfxCmd_FlushFront();
    if (!g_EffectsBeforeUi)
        EffectSystem_DrawBack();
    ScreenBreak_Draw();
    Gfx_FinishList();
    func_0883FCB0();
    Gfx_WaitVblank(g_FrameInterval);
    SystemDialog_UpdateDialogs(g_SystemDialog);
    {
        void *p = InstallTask_Get();
        if (p)
            InstallTask_UpdateDialog(p);
    }
    Gfx_SwapBuffers();
}
