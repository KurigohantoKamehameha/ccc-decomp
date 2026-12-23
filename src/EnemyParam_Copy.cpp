extern "C" {

typedef int s32;
typedef short s16;
typedef signed char s8;
typedef s32 M2C_UNK;
M2C_UNK memset(void *, M2C_UNK, M2C_UNK);
M2C_UNK memcpy(void *, s32, M2C_UNK);
extern s32 g_EnemyParamTbl;
s32 EnemyParam_Copy(void *arg0, s32 arg1)
{
  s16 temp_a0;
  s16 temp_a1;
  if (arg1 < 0x96)
  {
    memset(arg0, 0, 0x58);
    return 0;
  }
  temp_a0 = 0x48;
  memcpy(arg0, g_EnemyParamTbl + ((arg1 - 0x96) * temp_a0), 0x48);
  temp_a0 = *((s16 *) (((s8 *) arg0) + 0x10));
  temp_a1 = *((s16 *) (((s8 *) arg0) + 0x12));
  *((s32 *) (((s8 *) arg0) + 0x50)) = (s32) temp_a0;
  *((s32 *) (((s8 *) arg0) + 0x48)) = (s32) temp_a0;
  *((s32 *) (((s8 *) arg0) + 0x54)) = (s32) temp_a1;
  *((s32 *) (((s8 *) arg0) + 0x4C)) = (s32) temp_a1;
  return 1;
}

}
