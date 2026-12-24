#include "game/render_task.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/panel_surface.h"

extern "C" {
extern int D_08AEFE10;
extern Surface D_08AEFE20;
extern int D_08A2A388;
extern int D_08A2A37C[1];
extern int g_NamePlateLayer;
MobLayout *LayoutRes_Get(int, int);
void *SkillIcon_Get(void);
void SkillIcon_RequestFromNamePlate(void *);
int NamePlate_FindIconId(const char *);
void Surface_CtorWithImage(Surface *, SurfacePos *, int, int, int, int);
void __record_needed_destruction(void *);
void Surface_SetResource(Surface *, int);
void Surface_Draw(Surface *);
int RenderTask_DrawNameIcon(MobLayout *, RenderTask *);
}

static inline void SetPrio(Surface *s, int p)
{
    s->layer = p;
}

int RenderTask_DrawNameIcon(MobLayout *res, RenderTask *renderTask)
{
    const char *name = (const char *)renderTask->data;
    int r = 1;
    if (!name || ((MobPart *)res->parts)[(int)renderTask->param].frame == -1)
        return r;
    {
        MobPart *p = &((MobPart *)LayoutRes_Get(0x20, 1)->parts)[renderTask->param2];
        if (!p->color.rgba[3])
            return r;
        {
            void *q = SkillIcon_Get();
            if (q)
                SkillIcon_RequestFromNamePlate(q);
            int id = NamePlate_FindIconId(name);
            if (id != -1)
                D_08A2A388 = id;
            SurfacePos pos;
            float x = p->mtx[12], y = p->mtx[13];
            pos.x = x;
            pos.y = y;
            if (!D_08AEFE10) {
                D_08AEFE10 = r;
                Surface_CtorWithImage(&D_08AEFE20, &pos, D_08A2A388, p->color.word, p->priority + 1, true);
                __record_needed_destruction(D_08A2A37C);
            }
            D_08AEFE20.pos = pos;
            Surface_SetResource(&D_08AEFE20, D_08A2A388);
            D_08AEFE20.color = p->color.word;
            if (g_NamePlateLayer < 0)
                SetPrio(&D_08AEFE20, 0);
            else
                SetPrio(&D_08AEFE20, g_NamePlateLayer);
            Surface_Draw(&D_08AEFE20);
        }
    }
    return r;
}
