#include "game/mob_part.h"
#include "game/mob_layout.h"
#include "game/mob.h"
struct RenderTask;

extern "C" {
struct Sub3D1 {
    int flags;
    char pad04[0x10];
    int parent;
    int f18;
    float *images;
    char pad20[0x24];
    float offsetX;
    char pad48[0x1C];
    float offsetY;
    char pad68[0x3C];
    unsigned int scaleXFlags;
    char padA8[0x18];
    unsigned int scaleYFlags;
    char padC4[0x34];
    unsigned int rotXFlags;
    char padFC[0x18];
    unsigned int rotYFlags;
    char pad118[0x18];
    unsigned int rotZFlags;
};

int Layout_GetPartOffset(MobLayout *mobLayout, int a1, RenderTask *renderTask, float *a3, float *t0, float *t1)
{
    float *t2 = ((Sub3D1 *)renderTask)->images;
    struct MobKey *f50 = ((struct MobKey *)mobLayout->keys);
    int flag = 0;
    if (((Sub3D1 *)renderTask)->parent != -1) {
        a3[1] += (float)((struct MobPart *)mobLayout->parts)[((Sub3D1 *)renderTask)->parent].childOffsetY;
        flag = ((struct MobPart *)mobLayout->parts)[((Sub3D1 *)renderTask)->parent].flags & 0x100;
    }
    if (f50) {
        struct MobKey *p = &f50[a1];
        if (((p->flags & 0x10000) | flag) || (((Sub3D1 *)renderTask)->flags & 0x200)) {
            if (p->rotX != 0.0f) {
                t1[0] += p->rotX;
                ((Sub3D1 *)renderTask)->rotXFlags |= 0x80000000;
            }
            if (p->rotY != 0.0f) {
                t1[1] += p->rotY;
                ((Sub3D1 *)renderTask)->rotYFlags |= 0x80000000;
            }
            if (p->rotZ != 0.0f) {
                t1[2] += p->rotZ;
                ((Sub3D1 *)renderTask)->rotZFlags |= 0x80000000;
            }
            a3[0] += p->x;
            a3[1] += p->y;
            if (((Sub3D1 *)renderTask)->flags & 0x2000) {
                a3[0] += ((Sub3D1 *)renderTask)->offsetX;
                a3[1] += ((Sub3D1 *)renderTask)->offsetY;
            }
            t0[0] += p->scaleX;
            t0[1] += p->scaleY;
            ((Sub3D1 *)renderTask)->scaleXFlags |= 0x80000000;
            ((Sub3D1 *)renderTask)->scaleYFlags |= 0x80000000;
            p->flags &= ~0x10000;
            flag = 1;
        }
    } else {
        flag = 1;
    }
    if (*t2 != 0.0f) {
        t1[2] += *t2;
        ((Sub3D1 *)renderTask)->rotZFlags |= 0x80000000;
    }
    return flag;
}
}
