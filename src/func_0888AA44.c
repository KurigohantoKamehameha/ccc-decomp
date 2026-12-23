#include "game/layout.h"

struct P { int a; float b; };
struct G { char p[0x48]; int f48; };
struct O { char p[0x120]; char f120[0x4A0 - 0x120]; char f4A0[4]; char f4A4[0xC]; char f4B0; char f4B1; char pb[2]; char f4B4[0x10]; int f4C4; struct P f4C8; unsigned char f4D0; };
extern char D_089B76B0[1]; extern struct G *g_SystemDialog;
void MainMenu_SetParam(void *, struct P *); void MainMenu_SetPhase(void *, int); void func_0888AD7C(struct O *); int func_0888AE84(struct O *); void func_0888ADC8(struct O *); int func_0888AEA4(struct O *); void MainMenu_SetState(void *, char *, int); void Layout_Update(Layout *); void func_0888B308(void *);
void func_0888B398(void *); void func_0888B3A0(void *); int func_08875398(int, int); int func_088754DC(void); void func_0887543C(void); int func_088754BC(void);
void func_0888AA44(struct O *o){ struct P p;  switch (o->f4C4) { case 0: p = o->f4C8; p.a = 3; MainMenu_SetParam(o->f4B4, &p); func_0888B398(&o->f4B0); MainMenu_SetPhase(o->f4B4, 1); break; case 1: if (func_08875398(-1, -1) == 1) { func_0888AD7C(o); MainMenu_SetPhase(o->f4B4, 2); } else MainMenu_SetPhase(o->f4B4, 6); break; case 2: if (func_088754DC() && func_0888AE84(o)) { func_0887543C(); MainMenu_SetPhase(o->f4B4, 3); } break; case 3: if (func_088754BC() == 1) MainMenu_SetPhase(o->f4B4, 4); break; case 4: func_0888ADC8(o); MainMenu_SetPhase(o->f4B4, 5); break; case 5: if (func_0888AEA4(o)) MainMenu_SetPhase(o->f4B4, 6); break; case 6: MainMenu_SetState(o->f4B4, D_089B76B0, 0); func_0888B3A0(&o->f4B0); break; } func_0888B308(o->f120); }
