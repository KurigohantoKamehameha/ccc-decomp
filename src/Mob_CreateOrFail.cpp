#include "game/funcs.h"
#include "game/vec.h"
#include "game/mob.h"

extern "C" {
typedef struct Owner {
    char pad[0x50];
    void *buf;
    char pad54[0x84 - 0x54];
    int cap;
} Owner;

typedef struct Src {
    int f0;
    int f4;
    void *buf;
} Src;

void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Identity(Mat4 *);

Mob *Mob_CreateOrFail(int n, Owner *owner, int cap, unsigned int flags, Src *src)
{
    Owner *ow = owner;
    Mob *r = 0;
    Mob *p;
    int i;
    Mat4 m;
    p = (Mob *)Mem_New(sizeof(Mob));
    if (p)
        r = p;
    p = r;
    if (cap == -1)
        cap = ow->cap;
    p->flags = flags;
    p->layout = (Script *)owner;
    if (!(flags & 0x10)) {
        unsigned int size = cap * 0x34;
        p->keys = (MobKey *)Mem_NewArray(size);
        memset(p->keys, 0, size);
        ow->buf = p->keys;
    } else {
        p->keys = (MobKey *)src->buf;
    }
    p->packs = (int *)Mem_NewArray(n * 4);
    p->packCount = n;
    for (i = 0; i < n; i++)
        p->packs[i] = -1;
    p->step = 0x100;
    p->animIndex = 0;
    p->packIndex = 0;
    p->time = 0;
    p->scale = 1.0f;
    p->anim = 0;
    p->extraFromKey = -1;
    p->extraFrames = 0;
    p->trackEnabled = 0;
    Vfpu_Mat4Identity(&m);
    memcpy(&p->matrix, &m, sizeof(m));
    return r;
}
}
