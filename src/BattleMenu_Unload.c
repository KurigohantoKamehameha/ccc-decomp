#include "game/battle.h"
#include "game/layout.h"

typedef struct L { char d[0x60]; } L;
typedef struct O { L l0; L l60; L lC0[2]; L l180; L l1E0; L l240[2]; L l300; L l360; L l3C0; L l420; L l480; char p[0x710 - 0x4E0]; char f710[0x920 - 0x710]; char f920[0x60]; char f980[0x20]; } O;

extern int D_08A286A4; extern void *g_Sound;
void MenuIndicator_Release(void *); void func_0889CBF8(void *); void func_08857ABC(O *, int, int); void Layout_Release(Layout *); void FileBuf_Release(void *); void TexBank_Free(int); void ResTable_Remove(int); void LayoutRes_Unload(int); void func_08857B30(O *); void Sound_ReleaseSe(void *, int, int); void func_08872C90(void);
void BattleMenu_Unload(O *o){ int i; Battle *b; MenuIndicator_Release(o->f920); func_0889CBF8(o->f980); func_08857ABC(o, 0, 0); Layout_Release(&o->l480); Layout_Release(&o->l420); Layout_Release(&o->l0); Layout_Release(&o->l60); for (i = 0; i < 2; i++) { Layout_Release(&o->lC0[i]); Layout_Release(&o->l240[i]); } Layout_Release(&o->l180); Layout_Release(&o->l1E0); Layout_Release(&o->l300); Layout_Release(&o->l3C0); FileBuf_Release(o->f710); b = Battle_Get(); if (b && b->fBC > 0) TexBank_Free(0x1F6); TexBank_Free(0x1F5); TexBank_Free(0x1F4); TexBank_Free(0x1F9); ResTable_Remove(0x7D0); LayoutRes_Unload(0x7DD); LayoutRes_Unload(0x7DC); LayoutRes_Unload(0x7D0); LayoutRes_Unload(0x7D1); LayoutRes_Unload(0x7D2); LayoutRes_Unload(0x7D3); LayoutRes_Unload(0x7D4); LayoutRes_Unload(0x7D5); LayoutRes_Unload(0x7D6); LayoutRes_Unload(0x7D7); LayoutRes_Unload(0x7DB); if (b && b->fBC > 0) LayoutRes_Unload(0x7D8); func_08857B30(o); if (D_08A286A4 != -1) Sound_ReleaseSe(g_Sound, D_08A286A4, 0); func_08872C90(); }
