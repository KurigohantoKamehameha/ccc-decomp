#include "game/funcs.h"
#include "game/protos.h"
#include "game/actor_flag_groups.h"
#include "game/effect.h"
#include "game/actor_funcs.h"

extern "C" {
extern int FieldEffect_CountByActor(const char *);
extern Effect *FieldEffect_GetByActor(const char *, int);
extern void FieldEffect_Delete(Effect *);
extern unsigned int *AreaShape_FindByActor(Actor *);

void Actor_ShowByName(const char *name, int enabled)
{
    Actor *actor = Actor_FindByName(name);
    if (!actor)
        return;
    if (!enabled) {
        if (actor->flags & ACTOR_UNLINKED)
            return;
        int count = FieldEffect_CountByActor(name);
        int i;
        for (i = 0; i < count; ++i) {
            Effect *effect = FieldEffect_GetByActor(name, i);
            if (effect && (effect->key == 0x11F4000 || effect->key == 0x11F4002))
                FieldEffect_Delete(effect);
        }
        ActorMgr_Unlink(actor);
        unsigned int *flags = AreaShape_FindByActor(actor);
        if (flags)
            *flags |= 1;
    } else {
        if (!(actor->flags & ACTOR_UNLINKED))
            return;
        ActorMgr_Link(actor);
        unsigned int *flags = AreaShape_FindByActor(actor);
        if (flags)
            *flags &= ~1u;
    }
}
}
