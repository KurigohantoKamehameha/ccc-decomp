#include "game/render_task.h"
#include "game/layout_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/render_task_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void Text_Draw(
    float, float, float, float, int, int, const char *, int, unsigned int, int, unsigned int, int, int, int, int);

int RenderTask_DrawNameText(MobLayout *mobLayout, RenderTask *renderTask)
{
    const char *text = ((const char *)renderTask->data);
    if (text && ((MobPart *)mobLayout->parts)[(int)renderTask->param].frame != -1) {
        MobPart *part = &((MobPart *)((MobLayout *)LayoutRes_Get(0x24, 1))->parts)[renderTask->param2];
        if (part->color.rgba[3]) {
            Text_Draw(part->mtx[12], part->mtx[13] + 17.0f, part->baseScaleX, part->baseScaleY, -1, -1, text, 5,
                part->color.word, part->blend, 0x200000, mobLayout->layer, part->priority + 1, 0, 0);
        }
    }
    return 1;
}
#ifdef __cplusplus
}
#endif
