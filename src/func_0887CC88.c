#include "game/layout.h"

struct G { int a, b; void *f8[8]; void *f28[8]; };
struct O { char p[0x50]; Layout f50; Layout fB0; Layout f110; Layout f170; char pad1D0[0x1040]; char f1210[0x30]; char f1240[0x60]; char f12A0[0x70]; int f1310; char q[0x61C0 - 0x1314]; char f61C0[4]; };
extern struct G D_08B64FA8; extern char D_089B64B8[1];
void GameState_Set(int); void func_0889CBF8(void *); void MenuIndicator_Release(void *); void Layout_Release(Layout *); void TexBank_Free(int); void ResTable_Remove(int); void LayoutRes_Unload(int); void File_Free(void *); void FileRef_Free(struct G *); void InfoMatrix_SetState(void *, char *, unsigned int);
void func_0887CC88(struct O *o){ int i, j; if (o->f1310 == 1) GameState_Set(0); func_0889CBF8(o->f61C0); MenuIndicator_Release(o->f12A0); MenuIndicator_Release(o->f1240); Layout_Release(&o->f170); Layout_Release(&o->f110); Layout_Release(&o->fB0); Layout_Release(&o->f50); for (i = 7; i >= 0; i--) TexBank_Free(i + 0x13E); TexBank_Free(0x13D); ResTable_Remove(0x423); ResTable_Remove(0x422); ResTable_Remove(0x421); ResTable_Remove(0x420); LayoutRes_Unload(0x422); LayoutRes_Unload(0x421); LayoutRes_Unload(0x420); LayoutRes_Unload(0x41F); for (j = 7; j >= 0; j--) { File_Free(D_08B64FA8.f8[j]); D_08B64FA8.f8[j] = 0; File_Free(D_08B64FA8.f28[j]); D_08B64FA8.f28[j] = 0; } FileRef_Free(&D_08B64FA8); InfoMatrix_SetState(o->f1210, D_089B64B8, 0); }
