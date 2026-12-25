#include "game/layout_camera.h"
#include "game/render_task.h"
#include "game/dialog_box_funcs.h"
#include "game/gfx_cmd_funcs.h"
#include "game/gfx_vertex.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_task_funcs.h"
#include "game/name_plate_globals.h"
#include "game/rect.h"
#include "game/render_task_funcs.h"
#include "game/script_state.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/text_task_funcs.h"
#include "game/texture.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
void Gfx_DrawRing(float, float, float, float, float, float, int, int, int, int, int, int);
}

typedef struct RingTaskData {
    float radius;
    float radius2;
    int segments;
} RingTaskData;

int RenderTask_DrawRing(MobLayout *mobLayout, RenderTask *task)
{
    RingTaskData *data = (RingTaskData *)task->data;
    int r = 1;
    if (task->color.current.a) {
        Mat4 matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, task);
        Gfx_DrawRing(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, data->radius, data->radius2,
            data->segments, task->color.current.word, task->blend, task->frame, mobLayout->layer, task->priority);
    }
    return r;
}
