#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/render_task.h"

typedef struct Cam {
    float scale;
    char p4[0xC];
    Vec2A pos;
} Cam;

extern Cam *g_LayoutCamera;
extern Mat4A g_LayoutCameraMatrix;

static __inline Vec2A V2_Sub(float ax, float ay, float bx, float by)
{
    Vec2A r;
    r.x = ax - bx;
    r.y = ay - by;
    return r;
}

void RenderTask_ApplyCamera(Mat4A *m, RenderTask *b)
{
    if (b->flags & 0x20) {
        Vec2A d, e;
        Cam *c = g_LayoutCamera;
        float x = m->m[12];
        e = V2_Sub(x, m->m[13], c->pos.x, c->pos.y);
        d = e;
        m->m[12] = d.x;
        m->m[13] = d.y;
        if (g_LayoutCamera->scale != 1.0f)
            Vfpu_Mat4Mul(m, &g_LayoutCameraMatrix, m);
        b->position[0].base = m->m[12];
        b->position[1].base = m->m[13];
        b->position[2].base = m->m[14];
    }
}
