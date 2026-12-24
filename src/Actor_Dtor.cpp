#include "game/actor_funcs.h"
#include "game/actor_callback_funcs.h"
#include "game/chara_anim_paks_funcs.h"
#include "game/chara_rotation_list_funcs.h"
#include "game/effect_funcs.h"
#include "game/look_at_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"
#include "game/script_funcs.h"
#include "game/actor_globals.h"

extern "C" {

void __vec_delete(void *, int, int, void (*)(PaletteAnim *), int, int);

void Actor_Dtor(Actor *actor, unsigned int mode)
{
    if (actor) {
        actor->vtable = &Actor_vtable;
        if (actor->fx) {
            Effect_Delete((Effect *)actor->fx);
            actor->fx = 0;
        }
        Actor_FreePartFades(actor);
        __vec_delete(actor->paletteAnims, 4, sizeof(PaletteAnim), (void (*)(PaletteAnim *))PaletteAnim_Dtor, 0, 0);
        CharaAnimPaks_Dtor(&actor->animPaks, 2);
        ActorCallback_Dtor(&actor->materialAnimCallback, 2);
        LookAt_Dtor(&actor->motion, 2);
        CharaRotationList_Dtor((CharaRotationList *)&actor->rotations, 2);
        Model_Dtor(&actor->model, 2);
        if (&actor->script2)
            Script_Dtor((int)&actor->script2, 2);
        Script_Dtor((int)&actor->script, 2);
        if (mode & 1)
            Mem_Free(actor);
    }
}
}
