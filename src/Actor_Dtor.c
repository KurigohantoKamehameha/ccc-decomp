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

void Actor_Dtor(struct Actor *param_1,unsigned int param_2)

{
  if (param_1 != (void *)0x0) {
    param_1->vtable = &Actor_vtable;
    if (param_1->fx != (void *)0x0) {
      Effect_Delete(param_1->fx);
      param_1->fx = 0;
    }
    Actor_FreePartFades(param_1);
    __vec_delete((int)param_1 + 0xae0,4,0x420,(int)PaletteAnim_Dtor,0, 0);
    CharaAnimPaks_Dtor((int)param_1 + 0x8d0,2);
    ActorCallback_Dtor((void *)((int)param_1 + 0x8c0),2);
    LookAt_Dtor((void *)((int)param_1 + 0x630),2);
    CharaRotationList_Dtor((void *)((int)param_1 + 0x620),2);
    Model_Dtor((void *)((int)param_1 + 0x3f0),2);
    if ((int)param_1 + 0x260 != 0) {
      Script_Dtor((int)param_1 + 0x260,2);
    }
    Script_Dtor((int)param_1 + 0x100,2);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
}
