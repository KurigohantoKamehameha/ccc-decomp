#include "game/poem.h"

struct P2 { int a, b; }; extern struct P2 D_08B65660; extern char D_089BD5F0[1], D_089BD60C[1], D_089BD628[1], D_089BD648[1], D_089BD5D8[1], D_089BD5C8[1];
void *LayoutRes_Load(char *, int, int); void *ResTable_Add(char *, int); int TexBank_Load(char *, int, int); void PoemTask_SetState(void *, char *, int); void *File_Load(char *, int, void *, int, void *, int); void EffectSystem_AddPack(void *, int, int); int EffectSystem_IsOpen(void); void EffectSystem_Open(void);
void Poem_LoadAssets2(struct Poem *o){ if (o->fC0 == 0) { D_08B65660.a = 0; D_08B65660.b = 0; if (!LayoutRes_Load(D_089BD5F0, 0x410, 1) || !ResTable_Add(D_089BD60C, 0x41A) || !TexBank_Load(D_089BD628, 399, 0)) { PoemTask_SetState(o->state, D_089BD5D8, 0); } else { o->fD0 = File_Load(D_089BD648, 0, 0, -1, 0, 0); EffectSystem_AddPack(o->fD0, 1, 0); if (!EffectSystem_IsOpen()) { EffectSystem_Open(); o->fCD = 1; } PoemTask_SetState(o->state, D_089BD5C8, 0); } } }
