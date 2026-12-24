#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/model_funcs.h"

extern "C" {
void __vec_new(void *, int, int, Actor *(*)(Actor *));
void __record_needed_destruction(int *);
extern Vec3 g_SavedPlayerPos, D_08A28310;
extern int D_08A28324, g_CommonModelADtorNode, g_CommonModelBDtorNode;
extern Model g_CommonModelA, g_CommonModelB;

void ActorMgr_InitGlobal(void)
{
    __vec_new(g_ActorMgr, 4, sizeof(Actor), Actor_Ctor);
    __record_needed_destruction(&D_08A28324);
    Model_Ctor(&g_CommonModelA);
    __record_needed_destruction(&g_CommonModelADtorNode);
    Model_Ctor(&g_CommonModelB);
    __record_needed_destruction(&g_CommonModelBDtorNode);
    D_08A28310.z = D_08A28310.y = D_08A28310.x = g_SavedPlayerPos.z = g_SavedPlayerPos.y = g_SavedPlayerPos.x = 0.0f;
}
}
