#include "game/layout.h"

struct P { int a; float b; };
struct O { char p[0x120]; Layout f120; char pad180[0x32C]; char f4AC[8]; char f4B4[0x10]; int f4C4; char q[4]; float f4CC; };
extern char D_089B76B0[1];
void MainMenu_SetParam(void *, struct P *); void func_0888B380(void *); void MainMenu_SetPhase(void *, int); void func_088AFF14(void); void func_0888AD7C(struct O *); int func_088AFFF0(void); int func_0888AE84(struct O *); void func_088AFFAC(void); int func_088AFFE0(void); void func_0888ADC8(struct O *); int func_0888AEA4(struct O *); void MainMenu_SetState(void *, char *, int); void func_0888B388(void *); void Layout_Update(Layout *);
void func_0888A8D8(struct O *o){ struct P p; switch (o->f4C4) { case 0: p.b = o->f4CC; p.a = 1; MainMenu_SetParam(o->f4B4, &p); func_0888B380(o->f4AC); MainMenu_SetPhase(o->f4B4, 1); break; case 1: func_088AFF14(); func_0888AD7C(o); MainMenu_SetPhase(o->f4B4, 2); break; case 2: if (func_088AFFF0() && func_0888AE84(o)) { func_088AFFAC(); MainMenu_SetPhase(o->f4B4, 3); } break; case 3: if (func_088AFFE0()) MainMenu_SetPhase(o->f4B4, 4); break; case 4: func_0888ADC8(o); MainMenu_SetPhase(o->f4B4, 5); break; case 5: if (func_0888AEA4(o)) MainMenu_SetPhase(o->f4B4, 6); break; case 6: MainMenu_SetState(o->f4B4, D_089B76B0, 0); func_0888B388(o->f4AC); break; } Layout_Update(&o->f120); }
