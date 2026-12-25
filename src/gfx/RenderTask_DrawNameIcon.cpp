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
extern int g_NameIconReady;
extern Surface g_NameIconSurface;
extern int g_NameIconId;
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
                g_NameIconId = id;
            SurfacePos pos;
            float x = part->mtx[12], y = part->mtx[13];
            pos.x = x;
            pos.y = y;
            if (!g_NameIconReady) {
                g_NameIconReady = r;
                Surface_CtorWithImage(
                    &g_NameIconSurface, &pos, g_NameIconId, part->color.word, part->priority + 1, true);
                __record_needed_destruction(D_08A2A37C);
            }
            g_NameIconSurface.pos = pos;
            Surface_SetResource(&g_NameIconSurface, g_NameIconId);
            g_NameIconSurface.color = part->color.word;
            if (g_NamePlateLayer < 0)
                SetPrio(&g_NameIconSurface, 0);
            else
                SetPrio(&g_NameIconSurface, g_NamePlateLayer);
            Surface_Draw(&g_NameIconSurface);
        }
    }
    return r;
}
