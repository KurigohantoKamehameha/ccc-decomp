#include "game/save.h"
typedef struct Fx { int d[6]; } Fx;
extern unsigned char D_08A2B65A;
extern unsigned char D_08A2B658;
extern void *D_08A29B10;
extern void Gfx_FlushDisplayLists(void);
extern void func_089568F8(void);
extern void func_08956948(void);
extern void func_08956998(void);
extern void func_089620E0(void);
extern void func_088E257C(Fx *);
extern void func_088E25A8(Fx *);
extern void func_088E2840(Fx *, int, int, int);
extern void func_088E2708(Fx *, int, float);
extern void func_088E2A00(Fx *, int, int);
extern void func_088E26C4(Fx *);
extern void func_0893CBD0(int);
extern void func_088EE6C0(void);
extern void func_0894E5B4(void);
extern void func_088E3178(void);
extern void func_0883FCB0(void);
extern void Gfx_WaitVblank(int);
extern void func_089146E4(void *);
extern void *func_08913E38(void);
extern void func_08913E44(void *);
extern void func_088E2CD4(void);
void func_0896C554(void)
{
    Gfx_FlushDisplayLists();
    func_089568F8();
    if (D_08A2B65A) {
        func_08956948();
        func_08956998();
    }
    func_089620E0();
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
    func_0893CBD0(0);
    func_088EE6C0();
    if (!D_08A2B65A)
        func_08956948();
    func_0894E5B4();
    func_088E3178();
    func_0883FCB0();
    Gfx_WaitVblank(D_08A2B658);
    func_089146E4(D_08A29B10);
    {
        void *p = func_08913E38();
        if (p)
            func_08913E44(p);
    }
    func_088E2CD4();
}
