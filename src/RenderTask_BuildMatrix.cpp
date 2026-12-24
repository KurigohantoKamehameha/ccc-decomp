#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/render_task.h"
extern "C" {
void *memcpy(void *, const void *, unsigned);
void *memset(void *, int, unsigned);
void Vfpu_Mat4Identity(Mat4A *);
void Vfpu_Mat4Mul(Mat4A *, Mat4A *, Mat4A *);
void Vfpu_Mat4Translate(Mat4A *, Mat4A *, Vec4A *);
void sceVfpuMatrix4RotX(Mat4A *, Mat4A *, float);
void sceVfpuMatrix4RotY(Mat4A *, Mat4A *, float);
void sceVfpuMatrix4RotZ(Mat4A *, Mat4A *, float);
}

inline void Scale(Mat4A *o, Mat4A *a, Vec4A *v)
{
    Mat4A q;
    Vfpu_Mat4Identity(&q);
    q.m[0] = v->x;
    q.m[5] = v->y;
    q.m[10] = v->z;
    Vfpu_Mat4Mul(o, a, &q);
}

extern "C" int Layout_GetPartOffset(MobLayout *, int, RenderTask *, float *, float *, float *);

extern "C" void RenderTask_BuildMatrix(MobLayout *mobLayout, int i, RenderTask *renderTask, Mat4A *par)
{
    Vec4A v;
    Mat4A m;
    float r[3], s[3], t[3];
    int k;
    Vfpu_Mat4Identity(&m);
    for (k = 0; k < 3; k++) {
        r[k] = renderTask->position[k].current;
        s[k] = renderTask->scale[k].current / 100.0f;
        t[k] = renderTask->rotation[k].current;
    }
    if ((renderTask->type & 0xFFFF) == 8) {
        renderTask->flags &= ~0x100;
        if (!Layout_GetPartOffset(mobLayout, i, renderTask, r, s, t))
            return;
        renderTask->flags |= 0x100;
    }
    for (k = 0; k < 3; k++) {
        TaskWave *w = &renderTask->wave[k];
        int fl = w->flags;
        for (int j = 0; j < 3; j++, fl >>= 1) {
            if (!(fl & 1))
                continue;
            switch (j) {
            case 0:
                r[k] += w->current;
                break;
            case 1:
                s[k] += w->current / 100.0f;
                break;
            case 2:
                t[k] += w->current;
                break;
            }
        }
    }
    if (renderTask->rotation[1].flags & 0x80000000)
        sceVfpuMatrix4RotY(&m, &m, t[1] * 0.017453292f);
    if (renderTask->rotation[0].flags & 0x80000000)
        sceVfpuMatrix4RotX(&m, &m, t[0] * 0.017453292f);
    if (renderTask->rotation[2].flags & 0x80000000)
        sceVfpuMatrix4RotZ(&m, &m, t[2] * 0.017453292f);
    if ((renderTask->scale[0].flags | renderTask->scale[1].flags | renderTask->scale[2].flags) & 0x80000000) {
        v.x = s[0];
        v.y = s[1];
        v.z = s[2];
        v.w = 1.0f;
        Scale(&m, &m, &v);
    }
    v.x = r[0];
    v.y = r[1];
    v.z = r[2];
    v.w = 1.0f;
    Vfpu_Mat4Translate(&m, &m, &v);
    if (par) {
        Mat4A c;
        memcpy(&c, par, 0x40);
        Vfpu_Mat4Mul(&m, &m, &c);
    }
    if (renderTask->parent != -1) {
        Mat4A c;
        RenderTask *p = &((RenderTask *)mobLayout->parts)[renderTask->parent];
        memcpy(&c, ((Mat4A *)&p->matrix), 0x40);
        Vfpu_Mat4Mul(&m, &c, &m);
    } else if ((mobLayout->flags & 4) && !(renderTask->flags & 0x40)) {
        Mat4A c;
        memcpy(&c, ((Mat4A *)&mobLayout->matrix), 0x40);
        Vfpu_Mat4Mul(&m, &c, &m);
    }
    memcpy(((Mat4A *)&renderTask->matrix), &m, 0x40);
    renderTask->position[0].base = renderTask->matrix.m[12];
    renderTask->position[1].base = renderTask->matrix.m[13];
    renderTask->position[2].base = renderTask->matrix.m[14];
    renderTask->scale[0].base = s[0];
    renderTask->scale[1].base = s[1];
    renderTask->scale[2].base = s[2];
}