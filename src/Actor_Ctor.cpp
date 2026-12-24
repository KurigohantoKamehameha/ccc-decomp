#include "game/actor.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/script.h"

extern "C" {
ActorTextures *ActorTextures_Ctor(ActorTextures *);
void Actor_Reset(Actor *);
CharaAnimPaks *CharaAnimPaks_Ctor(CharaAnimPaks *);
ActorMotion *LookAt_Ctor(ActorMotion *);
ActorCallback *ActorCallback_Ctor(ActorCallback *);
void *CharaRotationList_Ctor(void *);
PaletteAnim *PaletteAnim_Ctor(PaletteAnim *);
Model *Model_Ctor(Model *);
void *__vec_new(void *, int, int, void *);
void *ActorRef_Ctor(void *);
extern int Actor_vtable;

Actor *Actor_Ctor(Actor *actor)
{
    actor->vtable = &Actor_vtable;
    actor->fade.state = 0;
    actor->fade.from.v = 0;
    actor->fade.to.v = 0;
    actor->fade.cur.v = -1;
    actor->fade.time = 0;
    actor->fade.length = 0;
    Script_Init(&actor->script);
    Script_Init(&actor->script2);
    Model_Ctor(&actor->model);
    CharaRotationList_Ctor(actor->rotations);
    LookAt_Ctor(&actor->motion);
    ActorCallback_Ctor(&actor->materialAnimCallback);
    CharaAnimPaks_Ctor(&actor->animPaks);
    actor->effect = 0;
    ActorTextures_Ctor(&actor->eyeTextures);
    ActorTextures_Ctor(&actor->mouthTextures);
    ActorTextures_Ctor(&actor->costumeTextures);
    actor->modelVariant = 1;
    actor->variant = -1;
    __vec_new(actor->paletteAnims, 4, sizeof(PaletteAnim), (void *)PaletteAnim_Ctor);
    actor->data = 0;
    actor->skillTable = 0;
    actor->f1B98 = 0;
    actor->fx = 0;
    __vec_new(actor->effects, 8, sizeof(ActorEffect *), (void *)ActorRef_Ctor);
    DList_Init(&actor->node);
    actor->node.actor = actor;
    DList_Init(&actor->link);
    actor->link.actor = actor;
    Actor_Reset(actor);
    actor->file = 0;
    actor->effect = 0;
    actor->attachment = 0;
    actor->textures = 0;
    actor->textureSet = 0;
    actor->data = 0;
    actor->charaId = -1;
    actor->skillTable = 0;
    return actor;
}
}
