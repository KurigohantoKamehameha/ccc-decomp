#include "game/actor.h"

extern int Actor_vtable;

void Effect_Delete(int);
void Actor_FreePartFades(Actor *);
void PaletteAnim_Dtor(PaletteAnim *);
void __vec_delete(void *, int, int, void (*)(PaletteAnim *), int, int);
void CharaAnimPaks_Dtor(CharaAnimPaks *, int);
void ActorCallback_Dtor(ActorCallback *, int);
void LookAt_Dtor(ActorMotion *, int);
void CharaRotationList_Dtor(void *, int);
void Model_Dtor(Model *, int);
void Script_Dtor(Script *, int);
void Mem_Free(void *);

void Actor_Dtor(Actor *actor, unsigned int mode)
{
    if (actor) {
        actor->vtable = &Actor_vtable;
        if (actor->fx) {
            Effect_Delete(actor->fx);
            actor->fx = 0;
        }
        Actor_FreePartFades(actor);
        __vec_delete(actor->paletteAnims, 4, sizeof(PaletteAnim), PaletteAnim_Dtor, 0, 0);
        CharaAnimPaks_Dtor(&actor->animPaks, 2);
        ActorCallback_Dtor(&actor->materialAnimCallback, 2);
        LookAt_Dtor(&actor->motion, 2);
        CharaRotationList_Dtor(&actor->rotations, 2);
        Model_Dtor(&actor->model, 2);
        if (&actor->script2)
            Script_Dtor(&actor->script2, 2);
        Script_Dtor(&actor->script, 2);
        if (mode & 1)
            Mem_Free(actor);
    }
}
