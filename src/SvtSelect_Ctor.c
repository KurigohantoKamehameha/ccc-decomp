#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
extern int SvtSelect_LoadAssets_method;
extern void *g_TaskList;
extern int SvtSelect_vtable;
extern void SvtSelectState_Ctor(void *);
extern void PopupDialog_Ctor(void *);
extern void Task_SetPriority(void *, int);
extern void SvtSelect_SetState(void *, void *, int);

SvtSelect *SvtSelect_Ctor(SvtSelect *s){ List_Init(s, 0); s->vtable = &SvtSelect_vtable; Layout_Init(&s->layout); SvtSelectState_Ctor(((char *)&s->state)); FileBuf_Ctor(((char *)&s->text)); PopupDialog_Ctor(((char *)&s->dialog)); List_PushBack(g_TaskList, s); Task_SetPriority(s, 7); SvtSelect_SetState(((char *)&s->state), &SvtSelect_LoadAssets_method, 0); g_GameState.flags |= 0x100000; return s; }
