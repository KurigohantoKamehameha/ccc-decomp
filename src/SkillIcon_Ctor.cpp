#include "game/layout.h"
#include "game/skill_icon.h"

extern "C" {
extern char SkillIcon_vtable[1], s_interface_cmn_i_con_ski_dat[1], g_SkillIconStateNone[1];
extern void *g_RootTask;
extern int g_LayoutHidden;
void Task_Ctor(struct SkillIcon *, int);
void Layout_Init(Layout *);
void SkillIconState_Ctor(void *);
void Task_AddChild(void *, struct SkillIcon *);
void Task_SetPriority(struct SkillIcon *, int);
void LayoutRes_Load(char *, int, int);
void Layout_Setup(Layout *, int, int, int, int, int);
void Layout_SetFlags(Layout *, int);
void Layout_SetPartOffset(Layout *, void *, float *);
void Layout_SetPriority(Layout *, int);
void SkillIcon_SetState(void *, char *, void *);

struct SkillIcon *SkillIcon_Ctor(struct SkillIcon *icon)
{
    float v[4];
    Task_Ctor(icon, 0);
    icon->vtable = SkillIcon_vtable;
    Layout_Init(&icon->layout);
    SkillIconState_Ctor(((char *)&icon->state));
    icon->flags = 0;
    Task_AddChild(g_RootTask, icon);
    Task_SetPriority(icon, 7);
    LayoutRes_Load(s_interface_cmn_i_con_ski_dat, 0x22, 1);
    Layout_Setup(&icon->layout, 0x22, 0, 0x10, 1, 1);
    Layout_SetFlags(&icon->layout, g_LayoutHidden);
    v[0] = 0.0f;
    v[1] = -168.0f;
    Layout_SetPartOffset(&icon->layout, 0, v);
    Layout_SetPriority(&icon->layout, 7);
    SkillIcon_SetState(((char *)&icon->state), g_SkillIconStateNone, 0);
    return icon;
}
}
