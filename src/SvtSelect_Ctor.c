#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/layout.h"

extern int SvtSelect_LoadAssets_method;
extern void *g_TaskList;
extern int SvtSelect_vtable;
extern void SvtSelectState_Ctor(void *);
extern void PopupDialog_Ctor(void *);
extern void Task_SetPriority(void *, int);
extern void SvtSelect_SetState(void *, void *, int);
typedef struct S { char p0[0x44]; void *vt; char p48[0x50 - 0x48]; Layout m50; char mB0[0xCC - 0xB0]; char mCC[0xE0 - 0xCC]; char mE0[4]; } S;
S *SvtSelect_Ctor(S *s){ List_Init(s, 0); s->vt = &SvtSelect_vtable; Layout_Init(&s->m50); SvtSelectState_Ctor(s->mB0); FileBuf_Ctor(s->mCC); PopupDialog_Ctor(s->mE0); List_PushBack(g_TaskList, s); Task_SetPriority(s, 7); SvtSelect_SetState(s->mB0, &SvtSelect_LoadAssets_method, 0); g_GameState.flags |= 0x100000; return s; }
