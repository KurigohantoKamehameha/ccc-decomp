#include "game/vec.h"
#include "game/render_task.h"
#include "game/vfpu_funcs.h"
#include "game/layout_globals.h"

typedef struct Cam {
    float scale;
    char p4[0xC];
    Vec2A pos;
} Cam;

static __inline Vec2A V2_Sub(float ax, float ay, float bx, float by)
{
    Vec2A r;
    r.x = ax - bx;
    r.y = ay - by;
    return r;
}

void RenderTask_ApplyCamera(Mat4A *matrix, RenderTask *task)
{
    if (task->flags & 0x20) {
        Vec2A d, e;
        Cam *camera = ((Cam *)g_LayoutCamera);
        float x = matrix->m[12];
        e = V2_Sub(x, matrix->m[13], camera->pos.x, camera->pos.y);
        d = e;
        matrix->m[12] = d.x;
        matrix->m[13] = d.y;
        if (((Cam *)g_LayoutCamera)->scale != 1.0f)
            Vfpu_Mat4Mul(matrix, ((Mat4A *)&g_LayoutCameraMatrix), matrix);
        task->position[0].base = matrix->m[12];
        task->position[1].base = matrix->m[13];
        task->position[2].base = matrix->m[14];
    }
}
