#include "game/layout.h"

struct P { int a; float b; };
struct G { char p[0x48]; int f48; };
struct O { char p[0x120]; Layout f120; char pad180[0x320]; char f4A0[4]; char f4A4[0xC]; char f4B0; char f4B1; char pb[2]; char f4B4[0x10]; int f4C4; struct P f4C8; unsigned char f4D0; };
extern char D_089B76B0[1]; extern struct G *g_SystemDialog;
void MainMenu_SetParam(void *, struct P *); void MainMenu_SetPhase(void *, int); void func_0888AD7C(struct O *); int func_0888AE84(struct O *); void func_0888ADC8(struct O *); int func_0888AEA4(struct O *); void MainMenu_SetState(void *, char *, int); void Layout_Update(Layout *); void func_0888B308(void *);
void func_0888B364(void *); void func_0888B370(void *); void func_0889AB20(int, int, int); int func_0889AC50(void); void func_0889ABE8(void); int func_0889AC40(void);
void func_0888A704(struct O *o){ struct P p; if (!g_SystemDialog) MainMenu_SetPhase(o->f4B4, 6); else if (!g_SystemDialog->f48) MainMenu_SetPhase(o->f4B4, 6); switch (o->f4C4) { case 0: p = o->f4C8; p.a = 5; MainMenu_SetParam(o->f4B4, &p); func_0888B364(o->f4A4); MainMenu_SetPhase(o->f4B4, 1); break; case 1: func_0889AB20(0, -1, -1); func_0888AD7C(o); MainMenu_SetPhase(o->f4B4, 2); break; case 2: if (func_0889AC50() && func_0888AE84(o)) { func_0889ABE8(); MainMenu_SetPhase(o->f4B4, 3); } break; case 3: { int r = func_0889AC40(); if (r == 1) MainMenu_SetPhase(o->f4B4, 4); else if (o->f4D0 == 1) MainMenu_SetPhase(o->f4B4, 6); } break; case 4: func_0888ADC8(o); MainMenu_SetPhase(o->f4B4, 5); break; case 5: if (func_0888AEA4(o)) MainMenu_SetPhase(o->f4B4, 6); break; case 6: MainMenu_SetState(o->f4B4, D_089B76B0, 0); func_0888B370(o->f4A4); break; } Layout_Update(&o->f120); }
