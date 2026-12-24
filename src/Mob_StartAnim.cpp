#include "game/script_state.h"
#include "game/mob.h"
#include "game/vec.h"

#ifdef __cplusplus
extern "C" {
#endif
typedef struct Head { short flags; int n; } Head;
typedef struct Entry { int id; Head *head; } Entry;
typedef struct Pack { void *p0; int id; int n; Entry *items; } Pack;
typedef struct Part { int flags; char p4[0x24]; int imageIndex, drawOrder; char p30[0x154]; int color; char p188[0x58]; } Part;

typedef struct Key { int time; float x, y, sx, sy, rx, ry, rz; int drawOrder, imageIndex, color, color2, flags; } Key;

Pack *ResTable_Get(int);
Entry *ResTable_GetItem(int, int);
int Mob_SampleTrack(Mob *, Key *, Head *, int, int, int);
void Vfpu_Mat4Identity(Mat44A *);
void Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
void sceVfpuMatrix4RotX(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotY(Mat44A *, const Mat44A *, float);
void sceVfpuMatrix4RotZ(Mat44A *, const Mat44A *, float);
void func_08998CAC(Mat44A *, const Mat44A *, const Vec4A *);
void *memcpy(void *, const void *, unsigned int);
static inline void Apply4(Mob *o, Part *p, Key *k, Head *h, int i, int t) { if (Mob_SampleTrack(o, &k[i], h, i, t, 0)) { p->imageIndex = ((Key *)o->keys)[i].imageIndex; p->drawOrder = ((Key *)o->keys)[i].drawOrder; p->color = ((Key *)o->keys)[i].color; } }
Entry *Mob_StartAnim(Mob *o, int pack, int id, int frame) {
    Script *m = o->layout;
    Entry *e = 0;
    int i, j;
    if (pack == -1) {
        for (i = 0; i < o->packCount; i++) {
            Pack *p = ResTable_Get(o->packs[i]);
            if (p) for (j = 0; j < p->n; j++) if (p->items[j].id == id) { e = &p->items[j]; break; }
        }
    } else e = ResTable_GetItem(o->packs[pack], id);
    if (e) {
        if (((int)o->flags) & 4) {
            Mat44A a, b;
            Vfpu_Mat4Identity(&a);
            if (((Entry *)o->anim)) {
                Vec4A v; Mat44A s;
                sceVfpuMatrix4RotY(&a, &a, ((Key *)o->keys)->ry * 0.017453292f);
                sceVfpuMatrix4RotX(&a, &a, ((Key *)o->keys)->rx * 0.017453292f);
                sceVfpuMatrix4RotZ(&a, &a, ((Key *)o->keys)->rz * 0.017453292f);
                v.x = ((Key *)o->keys)->x; v.y = ((Key *)o->keys)->y; v.z = 0.0f; v.w = 1.0f;
                func_08998CAC(&a, &a, &v);
                v.x = ((Key *)o->keys)->sx / 100.0f + 1.0f; v.y = ((Key *)o->keys)->sy / 100.0f + 1.0f; v.z = 1.0f; v.w = 1.0f;
                Vfpu_Mat4Identity(&s);
                s.m[0][0] = v.x; s.m[1][1] = v.y; s.m[2][2] = v.z;
                Vfpu_Mat4Mul(&a, &a, &s);
            }
            memcpy(&b, ((Mat44A *)&o->matrix), sizeof(Mat44A));
            Vfpu_Mat4Mul(&b, &b, &a);
            memcpy(((Mat44A *)&o->matrix), &b, sizeof(Mat44A));
        }
        o->anim = (void *)e;
        o->animIndex = id; o->time = frame << 8; o->packIndex = pack; o->extraFromKey = -1; o->extraFrames = 0;
        if (((Entry *)o->anim)) for (i = 0; i < m->taskCount; i++) {
            Part *p = &((Part *)m->tasks)[i];
            if (p->flags & 1) {
                if (((Entry *)o->anim)->head->flags & 2) Apply4(o, p, ((Key *)o->keys), ((Entry *)o->anim)->head, i, o->time); else Apply4(o, p, ((Key *)o->keys), ((Entry *)o->anim)->head, i, o->time);
                ((Key *)o->keys)[i].flags |= 0x10000;
            }
        }
    }
    o->flags &= ~2;
    return ((Entry *)o->anim);
}
#ifdef __cplusplus
}
#endif
