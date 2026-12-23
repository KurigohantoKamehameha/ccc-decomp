#include "game/funcs.h"
#include "game/save.h"
typedef struct Fx { int d[6]; } Fx;
extern unsigned char D_08A2B65A;
extern unsigned char D_08A2B658;
extern void *D_08A29B10;
extern void EffectSystem_DrawFront(void);
extern void EffectSystem_DrawBack(void);
extern void EffectSystem_DrawOverlay(void);
extern void BgField_DrawCurrentModelShadows(void);
extern void func_088E257C(Fx *);
extern void func_088E25A8(Fx *);
extern void func_088E2840(Fx *, int, int, int);
extern void func_088E2708(Fx *, int, float);
extern void func_088E2A00(Fx *, int, int);
extern void func_088E26C4(Fx *);
extern void ScreenFilter_Draw(int);
extern void func_088EE6C0(void);
extern void ScreenBreak_Draw(void);
extern void func_088E3178(void);
extern void func_0883FCB0(void);
extern void SystemDialog_UpdateDialogs(void *);
extern void *InstallTask_Get(void);
extern void InstallTask_UpdateDialog(void *);
extern void func_088E2CD4(void);
void Frame_End(void)
{
    Gfx_FlushDisplayLists();
    EffectSystem_DrawFront();
    if (D_08A2B65A) {
        EffectSystem_DrawBack();
        EffectSystem_DrawOverlay();
    }
    BgField_DrawCurrentModelShadows();
    if (g_GameState.ev[0] | g_GameState.ev[4] | g_GameState.ev[7]) {
        Fx fx;
        func_088E257C(&fx);
        func_088E25A8(&fx);
        if (g_GameState.ev[0])
            func_088E2840(&fx, g_GameState.ev[1], g_GameState.ev[2], g_GameState.ev[3]);
        if (g_GameState.ev[4])
            func_088E2708(&fx, g_GameState.ev[6], (float)g_GameState.ev[5]);
        if (g_GameState.ev[7])
            func_088E2A00(&fx, g_GameState.ev[8], g_GameState.ev[9]);
        func_088E26C4(&fx);
    }
    ScreenFilter_Draw(0);
    func_088EE6C0();
    if (!D_08A2B65A)
        EffectSystem_DrawBack();
    ScreenBreak_Draw();
    func_088E3178();
    func_0883FCB0();
    Gfx_WaitVblank(D_08A2B658);
    SystemDialog_UpdateDialogs(D_08A29B10);
    {
        void *p = InstallTask_Get();
        if (p)
            InstallTask_UpdateDialog(p);
    }
    func_088E2CD4();
}
