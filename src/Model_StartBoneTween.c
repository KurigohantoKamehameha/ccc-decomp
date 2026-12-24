#include "game/vec.h"
#include "game/model.h"
struct Slot {
    int mode;
    int time;
    int duration;
    int fC;
    struct Vec3W from;
    struct Vec3W to;
    struct Vec3W step;
    struct Vec3W current;
};
struct Entry {
    char pad[0x10];
    struct Slot position;
    struct Slot scale;
    struct Slot rotation;
};

struct Entry *Model_GetBoneTween(struct Model *, int);
void Model_StartBoneTween(struct Model *s, int a1, int idx, int a3, int a4, struct Vec3W *v1, struct Vec3W *v2, struct Vec3W *v3) {
    struct Slot *slot = 0;
    struct Entry *e;
    if (idx < 0 || idx >= 3) return;
    e = Model_GetBoneTween(s, a1);
    if (!e) return;
    switch (idx) {
    case 0: slot = &e->position; break;
    case 1: slot = &e->scale; break;
    case 2: slot = &e->rotation; break;
    }
    slot->mode = a3;
    slot->time = 0;
    slot->duration = a4;
    slot->from = *v1;
    slot->to = *v2;
    slot->step = *v3;
    slot->current = slot->from;
    s->flags |= 0x200;
}
