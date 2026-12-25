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
int Gfx_DrawCircleGradient(float, float, float, float, float, int, int, int, int, int, int, int);
}

typedef struct CircleGradientTaskData {
    float radius;
    int segments;
    LayoutColor centerColor;
    LayoutColor edgeColor;
} CircleGradientTaskData;

extern "C" {
int RenderTask_DrawCircleGradient(MobLayout *mobLayout, RenderTask *task)
{
    CircleGradientTaskData *data = (CircleGradientTaskData *)task->data;
    int r = 1;
    if (task->color.current.a) {
        Mat4 matrix;
        LayoutColor k0, k1;
        memcpy(&matrix, &task->matrix, sizeof(Mat4));
        RenderTask_ApplyCamera((Mat4A *)&matrix, task);
        k0.word = data->centerColor.word;
        k1.word = data->edgeColor.word;
        k0.a = data->centerColor.a * (float)task->color.current.a / 255.0f;
        k1.a = data->edgeColor.a * (float)task->color.current.a / 255.0f;
        Gfx_DrawCircleGradient(matrix.m[12], matrix.m[13], task->scale[0].base, task->scale[1].base, data->radius,
            data->segments, k0.word, k1.word, task->blend, task->frame, mobLayout->layer, task->priority);
    }
    return r;
}

}
