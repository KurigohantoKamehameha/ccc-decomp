extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
int Day_GetIndexInRound(int);
extern M2C_UNK g_Save;
s32 Day_GetNumberInRound(s32 arg0)
{
  s32 var_a0;
  s32 var_a1;
  var_a0 = arg0;
  var_a1 = var_a0 < 0xA;
  if (var_a0 == (-1))
  {
    var_a0 = *((s32 *) (((s8 *) (&g_Save)) + 0x68));
    ;
  }
  if ((var_a0 < 0xA) == 0)
  {
    return Day_GetIndexInRound(var_a0) + 1;
  }
  return 0;
}

}
