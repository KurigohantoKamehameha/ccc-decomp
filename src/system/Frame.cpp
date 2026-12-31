#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/frame_funcs.h"
#include "game/frame_globals.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/install_task_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/psp_funcs.h"
#include "game/render_queue_funcs.h"
#include "game/save.h"
#include "game/screen_break_funcs.h"
#include "game/screen_buffers.h"
#include "game/screen_filter_funcs.h"
#include "game/screen_fx_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/gu.h"
#include "game/render_queue.h"
#ifdef CCC_PORT
#include "fast_forward.h"
#include "../dialog/notice.h"
#endif

void Frame_SetEffectsBeforeUi(unsigned char enabled)
{
    g_EffectsBeforeUi = enabled;
}

void Frame_Begin(void)
{
    RenderQueue_Select(RENDER_QUEUE_MAIN);
    Gfx_StartList();
    Gfx_ResetState();
    sceGuClear(GU_CLEAR_COLOR | GU_CLEAR_STENCIL | GU_CLEAR_DEPTH | GU_CLEAR_FAST);
    GfxCmd_ResetLists();
}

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
        ScreenBuffers buffers;
        ScreenFx_Ctor(&buffers);
        ScreenFx_Begin(&buffers);
        if (g_GameState.screenParams[0])
            ScreenFx_DrawBloom(
                &buffers, g_GameState.screenParams[1], g_GameState.screenParams[2], g_GameState.screenParams[3]);
        if (g_GameState.screenParams[4])
            ScreenFx_DrawZoom(&buffers, g_GameState.screenParams[6], (float)g_GameState.screenParams[5]);
        if (g_GameState.screenParams[7])
            ScreenFx_DrawShifted(&buffers, g_GameState.screenParams[8], g_GameState.screenParams[9]);
        ScreenFx_End(&buffers);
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
        void *installTask = InstallTask_Get();
        if (installTask)
            InstallTask_UpdateDialog((InstallTask *)installTask);
    }
#ifdef CCC_PORT
    FastForward_Draw();
    Notice_Draw();
#endif
    Gfx_SwapBuffers();
}

void Frame_Run(void)
{
    Task *task = (Task *)InstallNotice_Get();
    if (InstallNotice_IsOpen((InstallNotice *)task)) {
        Pad_Update(&g_Pad);
        task->Update();
        Frame_Begin();
        task->Draw();
        GfxCmd_FlushFront();
        Gfx_FlushDisplayLists();
        Gfx_FinishList();
        Battle_HandleSuspend();
        Gfx_SwapBuffers();
    } else {
        Battle *battle = Battle_Get();
        if (battle) {
            battle->Update();
            battle->Draw();
        }
        Battle_HandleSuspend();
    }
    Gfx_WaitVblank(g_FrameInterval);
}
