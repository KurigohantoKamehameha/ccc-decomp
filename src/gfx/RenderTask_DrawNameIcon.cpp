#include "game/render_task.h"
#include "game/layout_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/panel_surface.h"
#include "game/name_plate_funcs.h"
#include "game/render_task_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/surface_funcs.h"
#include "game/name_plate_globals.h"

extern "C" {
extern int D_08AEFE10;
extern Surface D_08AEFE20;
extern int D_08A2A388;
extern int D_08A2A37C[1];
void Surface_CtorWithImage(Surface *, SurfacePos *, int, int, int, int);
void __record_needed_destruction(void *);
}

static inline void SetPrio(Surface *surface, int layer)
{
    surface->layer = layer;
}

int RenderTask_DrawNameIcon(MobLayout *layout, RenderTask *renderTask)
{
    const char *name = (const char *)renderTask->data;
    int r = 1;
    if (!name || ((MobPart *)layout->parts)[(int)renderTask->param].frame == -1)
        return r;
    {
        MobPart *part = &((MobPart *)((MobLayout *)LayoutRes_Get(0x20, 1))->parts)[renderTask->param2];
        if (!part->color.rgba[3])
            return r;
        {
            void *skillIcon = (void *)SkillIcon_Get();
            if (skillIcon)
                SkillIcon_RequestFromNamePlate((SkillIcon *)skillIcon);
            int id = NamePlate_FindIconId(name);
            if (id != -1)
                D_08A2A388 = id;
            SurfacePos pos;
            float x = part->mtx[12], y = part->mtx[13];
            pos.x = x;
            pos.y = y;
            if (!D_08AEFE10) {
                D_08AEFE10 = r;
                Surface_CtorWithImage(&D_08AEFE20, &pos, D_08A2A388, part->color.word, part->priority + 1, true);
                __record_needed_destruction(D_08A2A37C);
            }
            D_08AEFE20.pos = pos;
            Surface_SetResource(&D_08AEFE20, D_08A2A388);
            D_08AEFE20.color = part->color.word;
            if (g_NamePlateLayer < 0)
                SetPrio(&D_08AEFE20, 0);
            else
                SetPrio(&D_08AEFE20, g_NamePlateLayer);
            Surface_Draw(&D_08AEFE20);
        }
    }
    return r;
}
