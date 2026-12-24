#include "game/layout.h"

struct O { char p[0x44]; void *vt; char q[0x50 - 0x48]; Layout f50; char fB0[0x18]; int fC8; };
extern char SkillIcon_vtable[1], D_089B7F78[1], D_089B7F70[1]; extern void *g_TaskList; extern int g_LayoutHidden;
void List_Init(struct O *, int); void Layout_Init(Layout *); void SkillIconState_Ctor(void *); void List_PushBack(void *, struct O *); void Task_SetPriority(struct O *, int); void LayoutRes_Load(char *, int, int); void Layout_Setup(Layout *, int, int, int, int, int); void Layout_SetFlags(Layout *, int); void Layout_SetPartOffset(Layout *, void *, float *); void Layout_SetPriority(Layout *, int); void SkillIcon_SetState(void *, char *, void *);
struct O *SkillIcon_Ctor(struct O *o){ float v[4]; List_Init(o, 0); o->vt = SkillIcon_vtable; Layout_Init(&o->f50); SkillIconState_Ctor(o->fB0); o->fC8 = 0; List_PushBack(g_TaskList, o); Task_SetPriority(o, 7); LayoutRes_Load(D_089B7F78, 0x22, 1); Layout_Setup(&o->f50, 0x22, 0, 0x10, 1, 1); Layout_SetFlags(&o->f50, g_LayoutHidden); v[0] = 0.0f; v[1] = -168.0f; Layout_SetPartOffset(&o->f50, 0, v); Layout_SetPriority(&o->f50, 7); SkillIcon_SetState(o->fB0, D_089B7F70, 0); return o; }
