extern "C" {

void *Actor_Ctor(void *);
void *Model_Ctor(void *);
int __vec_new(int, int, int, int);
int __record_needed_destruction(int *);
extern int g_SavedPlayerPos;
extern int D_08A28310;
extern int D_08A28324;
extern int g_CommonModelADtorNode;
extern int g_CommonModelBDtorNode;
extern int g_ActorMgr;
extern int g_CommonModelA;
extern int g_CommonModelB;
void ActorMgr_InitGlobal(void)
{
  __vec_new((int) (&g_ActorMgr), 4, 0x1C10, (int) Actor_Ctor);
  __record_needed_destruction(&D_08A28324);
  Model_Ctor(&g_CommonModelA);
  __record_needed_destruction(&g_CommonModelADtorNode);
  Model_Ctor(&g_CommonModelB);
  __record_needed_destruction(&g_CommonModelBDtorNode);
  *((float *) (((signed char *) (&D_08A28310)) + 8)) = (*((float *) (((signed char *) (&D_08A28310)) + 4)) = (*((float *) (((signed char *) (&D_08A28310)) + 0)) = (*((float *) (((signed char *) (&g_SavedPlayerPos)) + 8)) = (*((float *) (((signed char *) (&g_SavedPlayerPos)) + 4)) = (*((float *) (((signed char *) (&g_SavedPlayerPos)) + 0)) = 0.0f)))));
}

}
