#include "game/funcs.h"
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int pad[2]; int f50; int r[9]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A289A8;
extern "C" void ResTable_Remove(int);
extern "C" void Mob_Delete(int);
extern "C" void GameUi_SetNamePlateLayer(int);
extern "C" void GameUi_SetDialogTextLayer(int);
extern "C" void GameUi_SetDialogFrameLayer(int);
extern "C" void GameOver_Unload(void){ if (D_08A289A8) { LayoutRes_Unload(0x3D); LayoutRes_Unload(0x3E); TexBank_Free(0x114); ResTable_Remove(0x1A); Mob_Delete(D_08A289A8->f48); Mob_Delete(D_08A289A8->f4C); delete D_08A289A8; D_08A289A8 = 0; GameUi_SetNamePlateLayer(-1); GameUi_SetDialogTextLayer(-1); GameUi_SetDialogFrameLayer(-1); } }
