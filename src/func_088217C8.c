#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_flag_groups.h"

typedef struct {
    char pad00[0x160];
    int kind;
} NamedEffect;

extern int func_0895B2AC(const char *);
extern NamedEffect *func_0895B2E4(const char *, int);
extern void func_0895B274(NamedEffect *);
extern void func_08808DB8(Actor *);
extern void func_08808CC4(Actor *);
extern unsigned int *AreaShape_FindByActor(Actor *);

void func_088217C8(const char *name, int enabled)
{
    Actor *actor = Actor_FindByName(name);
    if (!actor) return;
    if (!enabled) {
        if (actor->flags & 0x20) return;
        int count = func_0895B2AC(name);
        int i;
        for (i = 0; i < count; ++i) {
            NamedEffect *effect = func_0895B2E4(name, i);
            if (effect && (effect->kind == 0x11F4000 || effect->kind == 0x11F4002))
                func_0895B274(effect);
        }
        func_08808DB8(actor);
        unsigned int *flags = AreaShape_FindByActor(actor);
        if (flags) *flags |= 1;
    } else {
        if (!(actor->flags & 0x20)) return;
        func_08808CC4(actor);
        unsigned int *flags = AreaShape_FindByActor(actor);
        if (flags) *flags &= ~1u;
    }
}
