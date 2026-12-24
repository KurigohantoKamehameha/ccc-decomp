#include "game/save.h"
#include "game/screen_buffers.h"
#include "game/battle_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/frame_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/install_task_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/system_dialog_funcs.h"

extern "C" {
extern unsigned char g_EffectsBeforeUi;
extern unsigned char g_FrameInterval;
extern void *g_SystemDialog;
extern void ScreenFilter_Draw(int);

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
    SystemDialog_UpdateDialogs((SystemDialog *)g_SystemDialog);
    {
        void *p = InstallTask_Get();
        if (p)
            InstallTask_UpdateDialog((InstallTask *)p);
    }
    Gfx_SwapBuffers();
}
}
