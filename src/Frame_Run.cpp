#include "game/funcs.h"
extern "C" {
#include "game/battle.h"
typedef struct Pad Pad;
extern Pad g_Pad;
extern unsigned char g_FrameInterval;
extern Task *InstallNotice_Get(void);
extern int InstallNotice_IsOpen(Task *);
extern void Pad_Update(Pad *);
extern void Frame_Begin(void);
extern void GfxCmd_FlushFront(void);
extern void Gfx_FinishList(void);
extern void func_0883FCB0(void);
extern void Gfx_SwapBuffers(void);

void Frame_Run(void)
{
    Task *t = InstallNotice_Get();
    if (InstallNotice_IsOpen(t)) {
        Pad_Update(&g_Pad);
        t->Update();
        Frame_Begin();
        t->Draw();
        GfxCmd_FlushFront();
        Gfx_FlushDisplayLists();
        Gfx_FinishList();
        func_0883FCB0();
        Gfx_SwapBuffers();
    } else {
        Battle *b = Battle_Get();
        if (b) {
            b->Update();
            b->Draw();
        }
        func_0883FCB0();
    }
    Gfx_WaitVblank(g_FrameInterval);
}

}
