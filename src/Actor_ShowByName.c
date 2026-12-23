#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_flag_groups.h"

typedef struct {
    char pad00[0x160];
    int kind;
} NamedEffect;

extern int FieldEffect_CountByActor(const char *);
extern NamedEffect *FieldEffect_GetByActor(const char *, int);
extern void FieldEffect_Delete(NamedEffect *);
extern void ActorMgr_Unlink(Actor *);
extern void ActorMgr_Link(Actor *);
extern unsigned int *AreaShape_FindByActor(Actor *);

void Actor_ShowByName(const char *name, int enabled)
{
    Actor *actor = Actor_FindByName(name);
    if (!actor) return;
    if (!enabled) {
        if (actor->flags & 0x20) return;
        int count = FieldEffect_CountByActor(name);
        int i;
        for (i = 0; i < count; ++i) {
            NamedEffect *effect = FieldEffect_GetByActor(name, i);
            if (effect && (effect->kind == 0x11F4000 || effect->kind == 0x11F4002))
                FieldEffect_Delete(effect);
        }
        ActorMgr_Unlink(actor);
        unsigned int *flags = AreaShape_FindByActor(actor);
        if (flags) *flags |= 1;
    } else {
        if (!(actor->flags & 0x20)) return;
        ActorMgr_Link(actor);
        unsigned int *flags = AreaShape_FindByActor(actor);
        if (flags) *flags &= ~1u;
    }
}
