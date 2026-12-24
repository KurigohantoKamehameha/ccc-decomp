#include "game/mob_anim.h"
#include "game/script_state.h"
#include "game/mob.h"
#include "game/vec.h"
#include "game/mob_part.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Pack {
    void *p0;
    int id;
    int n;
    MobAnimEntry *items;
} Pack;

Pack *ResTable_Get(int);
MobAnimEntry *ResTable_GetItem(int, int);
int Mob_SampleTrack(Mob *, MobKey *, MobAnim *, int, int, int);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void sceVfpuMatrix4RotX(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotY(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotZ(Mat44A *, const Mat44A *, float);
void Vfpu_Mat4Translate(Mat44A *, const Mat44A *, const Vec4A *);
void *memcpy(void *, const void *, unsigned int);

static inline void Apply4(Mob *o, MobPart *p, MobKey *k, MobAnim *h, int i, int t)
{
    if (Mob_SampleTrack(o, &k[i], h, i, t, 0)) {
        p->imageIndex = ((MobKey *)o->keys)[i].imageIndex;
        p->drawOrder = ((MobKey *)o->keys)[i].drawOrder;
        p->color.word = ((MobKey *)o->keys)[i].color.word;
    }
}

MobAnimEntry *Mob_StartAnim(Mob *o, int pack, int id, int frame)
{
    Script *m = o->layout;
    MobAnimEntry *e = 0;
    int i, j;
    if (pack == -1) {
        for (i = 0; i < o->packCount; i++) {
            Pack *p = ResTable_Get(o->packs[i]);
            if (p)
                for (j = 0; j < p->n; j++)
                    if (p->items[j].id == id) {
                        e = &p->items[j];
                        break;
                    }
        }
    } else
        e = ResTable_GetItem(o->packs[pack], id);
    if (e) {
        if (((int)o->flags) & 4) {
            Mat44A a, b;
            Vfpu_Mat4Identity(&a);
            if (((MobAnimEntry *)o->anim)) {
                Vec4A v;
                Mat44A s;
                sceVfpuMatrix4RotY(&a, &a, ((MobKey *)o->keys)->rotY * 0.017453292f);
                sceVfpuMatrix4RotX(&a, &a, ((MobKey *)o->keys)->rotX * 0.017453292f);
                sceVfpuMatrix4RotZ(&a, &a, ((MobKey *)o->keys)->rotZ * 0.017453292f);
                v.x = ((MobKey *)o->keys)->x;
                v.y = ((MobKey *)o->keys)->y;
                v.z = 0.0f;
                v.w = 1.0f;
                Vfpu_Mat4Translate(&a, &a, &v);
                v.x = ((MobKey *)o->keys)->scaleX / 100.0f + 1.0f;
                v.y = ((MobKey *)o->keys)->scaleY / 100.0f + 1.0f;
                v.z = 1.0f;
                v.w = 1.0f;
                Vfpu_Mat4Identity(&s);
                s.m[0][0] = v.x;
                s.m[1][1] = v.y;
                s.m[2][2] = v.z;
                Vfpu_Mat4Mul(&a, &a, &s);
            }
            memcpy(&b, ((Mat44A *)&o->matrix), sizeof(Mat44A));
            Vfpu_Mat4Mul(&b, &b, &a);
            memcpy(((Mat44A *)&o->matrix), &b, sizeof(Mat44A));
        }
        o->anim = (void *)e;
        o->animIndex = id;
        o->time = frame << 8;
        o->packIndex = pack;
        o->extraFromKey = -1;
        o->extraFrames = 0;
        if (((MobAnimEntry *)o->anim))
            for (i = 0; i < m->taskCount; i++) {
                MobPart *p = &((MobPart *)m->tasks)[i];
                if (p->flags & 1) {
                    if (((MobAnimEntry *)o->anim)->anim->flags & 2)
                        Apply4(o, p, ((MobKey *)o->keys), ((MobAnimEntry *)o->anim)->anim, i, o->time);
                    else
                        Apply4(o, p, ((MobKey *)o->keys), ((MobAnimEntry *)o->anim)->anim, i, o->time);
                    ((MobKey *)o->keys)[i].flags |= 0x10000;
                }
            }
    }
    o->flags &= ~2;
    return ((MobAnimEntry *)o->anim);
}
#ifdef __cplusplus
}
#endif
