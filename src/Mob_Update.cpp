#include "game/script_state.h"
#include "game/mob.h"
#include "game/vec.h"

extern "C" {
typedef struct Head { short flags; int n, length; } Head;
typedef struct Entry { int id; Head *head; } Entry;
typedef struct Part { int flags; char p4[0x24]; int imageIndex, drawOrder; char p30[0x154]; int color; char p188[0x18]; Mat44A mat; } Part;

typedef struct Key { int time; float x, y, sx, sy, rx, ry, rz; int drawOrder, imageIndex, color, color2, flags; } Key;

int Mob_SampleTrack(Mob *, Key *, Head *, int, int, int);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void *memcpy(void *, const void *, unsigned int);
static inline void Apply(Mob *o, Part *p, Head *h, int i, int t, Key *k)
{
    if (Mob_SampleTrack(o, &k[i], h, i, t, 0)) {
        p->imageIndex = ((Key *)o->keys)[i].imageIndex;
        p->drawOrder = ((Key *)o->keys)[i].drawOrder;
        p->color = ((Key *)o->keys)[i].color;
    }
}
void Mob_Update(Mob *o)
{
    Script *m = o->layout;
    Mat44A a;
    int i;
    if (!((Entry *)o->anim)) return;
    if (((int)o->flags) & 0x20) {
        o->time -= o->step;
        o->flags &= ~0x40;
        if (o->time <= 0) {
            if (((int)o->flags) & 1) {
                o->time = (((Entry *)o->anim)->head->length + o->extraFrames) << 8;
                if (((int)o->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&o->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, &((Part *)m->tasks)->mat);
                    memcpy(((Mat44A *)&o->matrix), &a, sizeof(Mat44A));
                }
                o->flags |= 0x40;
            } else {
                o->time = 0;
                o->flags |= 2;
            }
        }
    } else {
        int end;
        o->time += o->step;
        o->flags &= ~0x40;
        end = (((Entry *)o->anim)->head->length + o->extraFrames) << 8;
        if (o->time >= end) {
            if (((int)o->flags) & 1) {
                o->time = 0;
                if (((int)o->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&o->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, &((Part *)m->tasks)->mat);
                    memcpy(((Mat44A *)&o->matrix), &a, sizeof(Mat44A));
                }
                o->flags |= 0x40;
            } else {
                o->time = end;
                o->flags |= 2;
            }
        }
    }
    for (i = 0; i < m->taskCount; i++) {
        Part *p = &((Part *)m->tasks)[i];
        if (p->flags & 1) {
            if (((Entry *)o->anim)->head->flags & 2) Apply(o, p, ((Entry *)o->anim)->head, i, o->time, ((Key *)o->keys));
            else Apply(o, p, ((Entry *)o->anim)->head, i, o->time, ((Key *)o->keys));
        }
    }
}
}
