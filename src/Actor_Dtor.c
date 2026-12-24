#include "game/funcs.h"
#include "game/actor.h"
extern int Actor_vtable;
int __vec_delete();
int Actor_FreePartFades();
int CharaAnimPaks_Dtor();
int LookAt_Dtor();
int ActorCallback_Dtor();
int CharaRotationList_Dtor();
int PaletteAnim_Dtor();
int Model_Dtor();
int Script_Dtor();
int Effect_Delete();

void Actor_Dtor(struct Actor *actor,unsigned int param_2)
{
  if (actor != (void *)0x0) {
    actor->vtable = &Actor_vtable;
    if (actor->fx != (void *)0x0) {
      Effect_Delete(actor->fx);
      actor->fx = 0;
    }
    Actor_FreePartFades(actor);
    __vec_delete((int)actor + 0xae0,4,0x420,(int)PaletteAnim_Dtor,0, 0);
    CharaAnimPaks_Dtor((int)actor + 0x8d0,2);
    ActorCallback_Dtor((void *)((int)actor + 0x8c0),2);
    LookAt_Dtor((void *)((int)actor + 0x630),2);
    CharaRotationList_Dtor((void *)((int)actor + 0x620),2);
    Model_Dtor((void *)((int)actor + 0x3f0),2);
    if ((int)actor + 0x260 != 0) {
      Script_Dtor((int)actor + 0x260,2);
    }
    Script_Dtor((int)actor + 0x100,2);
    if ((param_2 & 1) != 0) {
      Mem_Free(actor);
    }
  }
}
