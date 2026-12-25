#include "game/render_task.h"
#include "game/vec.h"
#include "game/mob_layout.h"
#include "game/mob.h"
#include "game/mob_part.h"
#include "game/libc_funcs.h"
#include "game/mob_funcs.h"
#include "game/mob_task_funcs.h"
#include "game/render_task_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"

struct Cam {
    float scale;
    char p4[0xC];
    Vec2A pos;
};

inline Vec2A Sub2(const Vec2A &a, const Cam *camera)
{
    Vec2A r;
    r.x = a.x - camera->pos.x;
    r.y = a.y - camera->pos.y;
    return r;
}

int MobTask_Update(MobLayout *mobLayout, MobPart *mobPart)
{
    MobLayout *layout = ((MobLayout *)mobPart->images);
    if (mobPart->frame == -1)
        return 1;
    Mat4A a, b;
    MobKey *keys = ((MobKey *)layout->keys);
    char *mob = (*(char **)&mobPart->childOffsetY);
    Mat4A *mat = ((Mat4A *)&mobPart->mtx);
    if (mob) {
        memcpy(&b, mat, 0x40);
        if (mobPart->flags & 0x20) {
            Vec2A p;
            p.x = b.m[12];
            p.y = b.m[13];
            p = Sub2(p, ((Cam *)g_LayoutCamera));
            b.m[12] = p.x;
            b.m[13] = p.y;
            if (((Cam *)g_LayoutCamera)->scale != 1.0f)
                Vfpu_Mat4Mul(&b, ((Mat4A *)&g_LayoutCameraMatrix), &b);
        }
        Mob_Update((Mob *)mob);
        memcpy(&a, mob + 0x40, 0x40);
        Vfpu_Mat4Mul(&a, &b, &a);
    } else {
        memcpy(&a, mat, 0x40);
    }
    for (int i = 0; i < layout->count; i++) {
        RenderTask *task = &((RenderTask *)layout->parts)[i];
        if (!(task->flags & 1))
            continue;
        Mat4A *parentMat;
        if (task->link != -1) {
            RenderTask *parent = &((RenderTask *)mobLayout->parts)[task->link];
            parentMat = ((Mat4A *)&parent->matrix);
            if (task->flags & 0x400)
                task->frame = parent->frame;
            if (keys)
                keys[i].flags |= 0x10000;
        } else {
            parentMat = 0;
        }
        RenderTask_BuildMatrix(layout, i, task, parentMat);
        if (mobPart->flags & 0x800) {
            Mat4A c;
            memcpy(&c, mat, 0x40);
            memcpy(&a, ((Mat4A *)&task->matrix), 0x40);
            Vfpu_Mat4Mul(&a, &c, &a);
            memcpy(((Mat4A *)&task->matrix), &a, 0x40);
        }
        if (task->link != -1) {
            ((RenderTask *)mobLayout->parts)[task->link].position[0].base = a.m[12];
            ((RenderTask *)mobLayout->parts)[task->link].position[1].base = a.m[13];
            ((RenderTask *)mobLayout->parts)[task->link].position[2].base = a.m[14];
        }
    }
    mobPart->baseX = a.m[12];
    mobPart->baseY = a.m[13];
    mobPart->baseZ = a.m[14];
    return 1;
}