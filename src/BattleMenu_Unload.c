#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
typedef struct L { char d[0x60]; } L;


extern int D_08A286A4; extern void *g_Sound;
void MenuIndicator_Release(void *); void ScrollBar_Release(void *); void BattleHud_SetHelpText(BattleHud *, int, int); void Layout_Release(Layout *); void FileBuf_Release(void *); void TexBank_Free(int); void ResTable_Remove(int); void LayoutRes_Unload(int); void BattleHud_ReleaseVs(BattleHud *); void Sound_ReleaseSe(void *, int, int); void CharaAssets_Free(void);
void BattleMenu_Unload(BattleHud *o){ int i; Battle *b; MenuIndicator_Release(((char *)&o->l920)); ScrollBar_Release(o->f980); BattleHud_SetHelpText(o, 0, 0); Layout_Release(((L *)&(*(L *)&o->l480))); Layout_Release(((L *)&(*(L *)&o->l420))); Layout_Release(((L *)&(*(L *)&o->l0))); Layout_Release(((L *)&(*(L *)&o->l60))); for (i = 0; i < 2; i++) { Layout_Release(&((L *)o->lC0)[i]); Layout_Release(&((L *)o->l240)[i]); } Layout_Release(((L *)&(*(L *)&o->l180))); Layout_Release(((L *)&(*(L *)&o->l1E0))); Layout_Release(((L *)&(*(L *)&o->l300))); Layout_Release(((L *)&(*(L *)&o->l3C0))); FileBuf_Release(o->f710); b = Battle_Get(); if (b && b->fBC > 0) TexBank_Free(0x1F6); TexBank_Free(0x1F5); TexBank_Free(0x1F4); TexBank_Free(0x1F9); ResTable_Remove(0x7D0); LayoutRes_Unload(0x7DD); LayoutRes_Unload(0x7DC); LayoutRes_Unload(0x7D0); LayoutRes_Unload(0x7D1); LayoutRes_Unload(0x7D2); LayoutRes_Unload(0x7D3); LayoutRes_Unload(0x7D4); LayoutRes_Unload(0x7D5); LayoutRes_Unload(0x7D6); LayoutRes_Unload(0x7D7); LayoutRes_Unload(0x7DB); if (b && b->fBC > 0) LayoutRes_Unload(0x7D8); BattleHud_ReleaseVs(o); if (D_08A286A4 != -1) Sound_ReleaseSe(g_Sound, D_08A286A4, 0); CharaAssets_Free(); }
