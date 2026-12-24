#include "game/mob_part.h"
#include "game/mob_anim.h"
#include "game/script_state.h"
#include "game/mob.h"
#include "game/vec.h"

extern "C" {

int Mob_SampleTrack(Mob *, MobKey *, MobAnim *, int, int, int);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void *memcpy(void *, const void *, unsigned int);

static inline void Apply(Mob *o, MobPart *p, MobAnim *h, int i, int t, MobKey *k)
{
    if (Mob_SampleTrack(o, &k[i], h, i, t, 0)) {
        p->imageIndex = ((MobKey *)o->keys)[i].imageIndex;
        p->drawOrder = ((MobKey *)o->keys)[i].drawOrder;
        p->color.word = ((MobKey *)o->keys)[i].color.word;
    }
}

void Mob_Update(Mob *o)
{
    Script *m = o->layout;
    Mat44A a;
    int i;
    if (!((MobAnimEntry *)o->anim))
        return;
    if (((int)o->flags) & 0x20) {
        o->time -= o->step;
        o->flags &= ~0x40;
        if (o->time <= 0) {
            if (((int)o->flags) & 1) {
                o->time = (((MobAnimEntry *)o->anim)->anim->length + o->extraFrames) << 8;
                if (((int)o->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&o->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)m->tasks)->mtx);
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
        end = (((MobAnimEntry *)o->anim)->anim->length + o->extraFrames) << 8;
        if (o->time >= end) {
            if (((int)o->flags) & 1) {
                o->time = 0;
                if (((int)o->flags) & 4) {
                    memcpy(&a, ((Mat44A *)&o->matrix), sizeof(Mat44A));
                    Vfpu_Mat4Mul(&a, &a, (Mat44A *)((MobPart *)m->tasks)->mtx);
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
        MobPart *p = &((MobPart *)m->tasks)[i];
        if (p->flags & 1) {
            if (((MobAnimEntry *)o->anim)->anim->flags & 2)
                Apply(o, p, ((MobAnimEntry *)o->anim)->anim, i, o->time, ((MobKey *)o->keys));
            else
                Apply(o, p, ((MobAnimEntry *)o->anim)->anim, i, o->time, ((MobKey *)o->keys));
        }
    }
}
}
