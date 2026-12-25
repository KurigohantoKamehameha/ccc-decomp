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

void RenderTask_ApplyCamera(Mat4A *m, RenderTask *task)
{
    if (task->flags & 0x20) {
        Vec2A d, e;
        Cam *camera = ((Cam *)g_LayoutCamera);
        float x = m->m[12];
        e = V2_Sub(x, m->m[13], camera->pos.x, camera->pos.y);
        d = e;
        m->m[12] = d.x;
        m->m[13] = d.y;
        if (((Cam *)g_LayoutCamera)->scale != 1.0f)
            Vfpu_Mat4Mul(m, ((Mat4A *)&g_LayoutCameraMatrix), m);
        task->position[0].base = m->m[12];
        task->position[1].base = m->m[13];
        task->position[2].base = m->m[14];
    }
}
