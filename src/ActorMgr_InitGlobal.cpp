extern "C" {

typedef int s32;
typedef signed char s8;
typedef float f32;
typedef s32 M2C_UNK;
void *Actor_Ctor(void *);
void *Model_Ctor(void *);
int __vec_new(int, int, int, int);
M2C_UNK __record_needed_destruction(M2C_UNK *);
extern M2C_UNK g_SavedPlayerPos;
extern M2C_UNK D_08A28310;
extern M2C_UNK D_08A28324;
extern M2C_UNK g_CommonModelADtorNode;
extern M2C_UNK g_CommonModelBDtorNode;
extern M2C_UNK g_ActorMgr;
extern M2C_UNK g_CommonModelA;
extern M2C_UNK g_CommonModelB;
void ActorMgr_InitGlobal(void)
{
  __vec_new((s32) (&g_ActorMgr), 4, 0x1C10, (s32) Actor_Ctor);
  __record_needed_destruction(&D_08A28324);
  Model_Ctor(&g_CommonModelA);
  __record_needed_destruction(&g_CommonModelADtorNode);
  Model_Ctor(&g_CommonModelB);
  __record_needed_destruction(&g_CommonModelBDtorNode);
  *((f32 *) (((s8 *) (&D_08A28310)) + 8)) = (*((f32 *) (((s8 *) (&D_08A28310)) + 4)) = (*((f32 *) (((s8 *) (&D_08A28310)) + 0)) = (*((f32 *) (((s8 *) (&g_SavedPlayerPos)) + 8)) = (*((f32 *) (((s8 *) (&g_SavedPlayerPos)) + 4)) = (*((f32 *) (((s8 *) (&g_SavedPlayerPos)) + 0)) = 0.0f)))));
}

}
