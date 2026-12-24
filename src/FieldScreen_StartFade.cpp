#include "game/field_scene.h"
#include "game/render_task.h"
#include "game/script_state.h"
#include "game/mob_layout.h"

extern "C" {
struct FieldScene *Field_Get(void);
void RenderTask_Clear(struct RenderTask *);
void RenderTask_BuildMatrix(struct MobLayout *, int, struct RenderTask *, void *);

void FieldScreen_StartFade(int a, int b, int c, int d)
{
    struct FieldScene *f = Field_Get();
    struct MobLayout *s;
    struct RenderTask *r;
    if (!f)
        return;
    s = ((MobLayout *)&f->script);
    r = (struct RenderTask *)(((char *)((Script *)s->parentScript)->tasks) + 0x8AC0);
    RenderTask_Clear(r);
    r->type = 2;
    r->param = (void *)0x1E0;
    r->param2 = 0x110;
    r->position[0].current = 240.0f;
    r->position[0].base = 240.0f;
    r->position[1].current = 136.0f;
    r->position[1].base = 136.0f;
    r->position[0].flags |= 0x80000000;
    r->position[1].flags |= 0x80000000;
    r->color.from = a;
    r->color.to = b;
    r->color.duration = c;
    r->color.time = 0;
    r->color.current = r->color.from;
    r->priority = 0xF;
    s->layer = d;
    r->color.flags |= 1;
    r->flags |= 3;
    RenderTask_BuildMatrix(s, 0x4A, r, 0);
}
}
