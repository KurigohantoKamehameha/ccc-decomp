#include "game/vec.h"
#include "game/model.h"
struct Slot {
    int f0;
    int f4;
    int f8;
    int fC;
    struct Vec3W v1;
    struct Vec3W v2;
    struct Vec3W v3;
    struct Vec3W v4;
};
struct Entry {
    char pad[0x10];
    struct Slot s0;
    struct Slot s1;
    struct Slot s2;
};

struct Entry *Model_GetBoneTween(struct Model *, int);
void Model_StartBoneTween(struct Model *s, int a1, int idx, int a3, int a4, struct Vec3W *v1, struct Vec3W *v2, struct Vec3W *v3) {
    struct Slot *slot = 0;
    struct Entry *e;
    if (idx < 0 || idx >= 3) return;
    e = Model_GetBoneTween(s, a1);
    if (!e) return;
    switch (idx) {
    case 0: slot = &e->s0; break;
    case 1: slot = &e->s1; break;
    case 2: slot = &e->s2; break;
    }
    slot->f0 = a3;
    slot->f4 = 0;
    slot->f8 = a4;
    slot->v1 = *v1;
    slot->v2 = *v2;
    slot->v3 = *v3;
    slot->v4 = slot->v1;
    s->flags |= 0x200;
}
