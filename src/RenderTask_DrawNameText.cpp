#include "game/render_task.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"

#ifdef __cplusplus
extern "C" {
#endif
void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

MobLayout *LayoutRes_Get(int, int);

int RenderTask_DrawNameText(MobLayout *r, RenderTask *a)
{
    const char *text = ((const char *)a->data);
    if (text && ((MobPart *)r->parts)[(int)a->param].frame != -1) {
        MobPart *p = &((MobPart *)LayoutRes_Get(0x24, 1)->parts)[a->param2];
        if (p->color.rgba[3]) {
            Text_Draw(p->mtx[12], p->mtx[13] + 17.0f, p->baseScaleX, p->baseScaleY, -1, -1, text, 5, p->color.word,
                p->blend, 0x200000, r->layer, p->priority + 1, 0, 0);
        }
    }
    return 1;
}
#ifdef __cplusplus
}
#endif
