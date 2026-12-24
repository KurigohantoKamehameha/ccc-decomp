#include "game/render_task.h"
#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/mob.h"
#include "game/mob_part.h"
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

struct Cam {
    float scale;
    char p4[0xC];
    Vec2A pos;
};

extern "C" {
extern Cam *g_LayoutCamera;
extern Mat4A g_LayoutCameraMatrix;
void Mob_Update(void *);
void RenderTask_BuildMatrix(MobLayout *, int, RenderTask *, Mat4A *);
}

inline Vec2A Sub2(const Vec2A &a, const Cam *b)
{
    Vec2A r;
    r.x = a.x - b->pos.x;
    r.y = a.y - b->pos.y;
    return r;
}

extern "C" int MobTask_Update(MobLayout *mobLayout, MobPart *mobPart)
{
    MobLayout *s = ((MobLayout *)mobPart->images);
    if (mobPart->frame == -1)
        return 1;
    Mat4A a, b;
    MobKey *kf = ((MobKey *)s->keys);
    char *mob = (*(char **)&mobPart->childOffsetY);
    Mat4A *mat = ((Mat4A *)&mobPart->mtx);
    if (mob) {
        memcpy(&b, mat, 0x40);
        if (mobPart->flags & 0x20) {
            Vec2A p;
            p.x = b.m[12];
            p.y = b.m[13];
            p = Sub2(p, g_LayoutCamera);
            b.m[12] = p.x;
            b.m[13] = p.y;
            if (g_LayoutCamera->scale != 1.0f)
                Vfpu_Mat4Mul(&b, &g_LayoutCameraMatrix, &b);
        }
        Mob_Update(mob);
        memcpy(&a, mob + 0x40, 0x40);
        Vfpu_Mat4Mul(&a, &b, &a);
    } else {
        memcpy(&a, mat, 0x40);
    }
    for (int i = 0; i < s->count; i++) {
        RenderTask *it = &((RenderTask *)s->parts)[i];
        if (!(it->flags & 1))
            continue;
        Mat4A *pm;
        if (it->link != -1) {
            RenderTask *par = &((RenderTask *)mobLayout->parts)[it->link];
            pm = ((Mat4A *)&par->matrix);
            if (it->flags & 0x400)
                it->frame = par->frame;
            if (kf)
                kf[i].flags |= 0x10000;
        } else {
            pm = 0;
        }
        RenderTask_BuildMatrix(s, i, it, pm);
        if (mobPart->flags & 0x800) {
            Mat4A c;
            memcpy(&c, mat, 0x40);
            memcpy(&a, ((Mat4A *)&it->matrix), 0x40);
            Vfpu_Mat4Mul(&a, &c, &a);
            memcpy(((Mat4A *)&it->matrix), &a, 0x40);
        }
        if (it->link != -1) {
            ((RenderTask *)mobLayout->parts)[it->link].position[0].base = a.m[12];
            ((RenderTask *)mobLayout->parts)[it->link].position[1].base = a.m[13];
            ((RenderTask *)mobLayout->parts)[it->link].position[2].base = a.m[14];
        }
    }
    mobPart->baseX = a.m[12];
    mobPart->baseY = a.m[13];
    mobPart->baseZ = a.m[14];
    return 1;
}