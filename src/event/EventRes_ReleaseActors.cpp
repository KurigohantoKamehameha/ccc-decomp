#include "game/event_res.h"
#include "game/actor_funcs.h"
#include "game/field_effect_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif

void EventRes_ReleaseActors(EventRes *res)
{
    int i;
    for (i = 0; i < 10; i++) {
        int id = res->actors[i].handle;
        if (id >= 0)
            FieldEffect_DeleteByTarget((int)Actor_FindById(id));
    }
}

#ifdef __cplusplus
}
#endif
