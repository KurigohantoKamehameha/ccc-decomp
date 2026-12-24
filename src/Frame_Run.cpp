extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/frame_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_funcs.h"
#include "game/install_notice_funcs.h"
#include "game/pad_funcs.h"
typedef struct Pad Pad;
extern Pad g_Pad;
extern unsigned char g_FrameInterval;

void Frame_Run(void)
{
    Task *t = (Task *)InstallNotice_Get();
    if (InstallNotice_IsOpen((InstallNotice *)t)) {
        Pad_Update(&g_Pad);
        t->Update();
        Frame_Begin();
        t->Draw();
        GfxCmd_FlushFront();
        Gfx_FlushDisplayLists();
        Gfx_FinishList();
        Battle_HandleSuspend();
        Gfx_SwapBuffers();
    } else {
        Battle *b = Battle_Get();
        if (b) {
            b->Update();
            b->Draw();
        }
        Battle_HandleSuspend();
    }
    Gfx_WaitVblank(g_FrameInterval);
}
}
