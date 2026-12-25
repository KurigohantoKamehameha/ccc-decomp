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
int Gfx_DrawRingGradient(float, float, float, float, float, float, int, int, int, int, int, int, int);
}

typedef struct RingGradientTaskData {
    float radius;
    float radius2;
    int segments;
    LayoutColor color1;
    LayoutColor color2;
} RingGradientTaskData;

extern "C" {
int RenderTask_DrawRingGradient(MobLayout *mobLayout, RenderTask *task)
{
    RingGradientTaskData *data = (RingGradientTaskData *)task->data;
    int r = 1;
    if (task->color.current.a) {
        LayoutColor k0, k1;
        Mat4A matrix;
        memcpy(&matrix, &task->matrix, sizeof(Mat4A));
        RenderTask_ApplyCamera(&matrix, task);
        k0.word = data->color1.word;
        k1.word = data->color2.word;
        k0.a = data->color1.a * (float)task->color.current.a / 255.0f;
        k1.a = data->color2.a * (float)task->color.current.a / 255.0f;
        Gfx_DrawRingGradient(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, data->radius,
            data->radius2, data->segments, k0.word, k1.word, task->blend, task->frame, mobLayout->layer,
            task->priority);
    }
    return r;
}

}
