#include "game/layout.h"

struct P { int a; float b; };
struct G { char p[0x48]; int f48; };
struct O { char p[0x120]; char f120[0x4A0 - 0x120]; char f4A0[4]; char f4A4[0xC]; char f4B0; char f4B1; char pb[2]; char f4B4[0x10]; int f4C4; struct P f4C8; unsigned char f4D0; };
extern char MainMenu_UpdateMain_method[1]; extern struct G *g_SystemDialog;
void MainMenu_SetParam(void *, struct P *); void MainMenu_SetPhase(void *, int); void MainMenu_PlayLeave(struct O *); int MainMenu_IsLeaveDone(struct O *); void MainMenu_PlayReturn(struct O *); int MainMenu_IsReturnDone(struct O *); void MainMenu_SetState(void *, char *, int); void Layout_Update(Layout *); void MainMenu_UpdateLayout(void *);
void MainMenuEquipPage_Enter(void *); void MainMenuEquipPage_Leave(void *); int EquipMenu_Open(int, int); int EquipMenu_IsReady(void); void EquipMenu_Start(void); int EquipMenu_IsDone(void);
void MainMenu_UpdateEquip(struct O *o){ struct P p;  switch (o->f4C4) { case 0: p = o->f4C8; p.a = 3; MainMenu_SetParam(o->f4B4, &p); MainMenuEquipPage_Enter(&o->f4B0); MainMenu_SetPhase(o->f4B4, 1); break; case 1: if (EquipMenu_Open(-1, -1) == 1) { MainMenu_PlayLeave(o); MainMenu_SetPhase(o->f4B4, 2); } else MainMenu_SetPhase(o->f4B4, 6); break; case 2: if (EquipMenu_IsReady() && MainMenu_IsLeaveDone(o)) { EquipMenu_Start(); MainMenu_SetPhase(o->f4B4, 3); } break; case 3: if (EquipMenu_IsDone() == 1) MainMenu_SetPhase(o->f4B4, 4); break; case 4: MainMenu_PlayReturn(o); MainMenu_SetPhase(o->f4B4, 5); break; case 5: if (MainMenu_IsReturnDone(o)) MainMenu_SetPhase(o->f4B4, 6); break; case 6: MainMenu_SetState(o->f4B4, MainMenu_UpdateMain_method, 0); MainMenuEquipPage_Leave(&o->f4B0); break; } MainMenu_UpdateLayout(o->f120); }
