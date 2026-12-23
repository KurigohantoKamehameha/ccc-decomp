extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK memcpy(void *, s32, M2C_UNK);
extern s32 g_MasterParamTbl;
s32 MasterParam_Copy(void *arg0, s32 arg1)
{
  void *new_var;
  int new_var2;
  s16 temp_a0;
  memcpy(arg0, (new_var2 = g_MasterParamTbl) + (arg1 * 0x12), 0x12);
  temp_a0 = *((s16 *) (((s8 *) arg0) + 4));
  new_var = arg0;
  *((s16 *) (((s8 *) new_var) + 0x14)) = temp_a0;
  *((s16 *) (((s8 *) arg0) + 0x12)) = temp_a0;
  return 1;
}

}
