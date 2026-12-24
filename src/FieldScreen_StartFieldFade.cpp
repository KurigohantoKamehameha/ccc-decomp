#include "game/mob_layout.h"
#include "game/render_task.h"
#include "game/field_scene.h"

extern "C" {
struct Q {
    char p[0x88];
    struct RenderTask *tasks;
};

struct T {
    char p[0x50];
    struct MobLayout s;
};

struct FieldScene *Field_Get(void);
void RenderTask_Clear(struct RenderTask *);
void RenderTask_BuildMatrix(struct MobLayout *, int, struct RenderTask *, void *);

void FieldScreen_StartFieldFade(int a, int b, int c, int arg3)
{
    struct FieldScene *f = Field_Get();
    struct MobLayout *s;
    struct RenderTask *r;
    if (!f)
        return;
    if (!((struct T *)f->screenTask))
        return;
    s = &((struct T *)f->screenTask)->s;
    r = ((struct Q *)s->parentScript)->tasks;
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
    r->color.flags |= 1;
    r->flags |= 3;
    RenderTask_BuildMatrix(s, 0, r, 0);
}
}
