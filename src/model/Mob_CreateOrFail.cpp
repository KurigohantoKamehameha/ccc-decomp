#include "game/vec.h"
#include "game/mob.h"
#include "game/mob_layout.h"
#include "game/vfpu_funcs.h"
#include "game/mem_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
Mob *Mob_CreateOrFail(int packCount, MobLayout *owner, int cap, unsigned int flags, Mob *src)
{
    MobLayout *ow = owner;
    Mob *mob = 0;
    Mob *p;
    int i;
    Mat4 m;
    p = (Mob *)Mem_New(sizeof(Mob));
    if (p)
        mob = p;
    p = mob;
    if (cap == -1)
        cap = ow->count;
    p->flags = flags;
    p->layout = (Script *)owner;
    if (!(flags & 0x10)) {
        unsigned int size = cap * sizeof(MobKey);
        p->keys = (MobKey *)Mem_NewArray(size);
        memset(p->keys, 0, size);
        ow->keys = p->keys;
    } else {
        p->keys = src->keys;
    }
    p->packs = (int *)Mem_NewArray(packCount * 4);
    p->packCount = packCount;
    for (i = 0; i < packCount; i++)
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
    return mob;
}
}
