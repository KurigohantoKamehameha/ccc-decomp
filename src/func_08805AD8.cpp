extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
int func_08805870(int);
extern M2C_UNK D_08AF5E18;
s32 func_08805AD8(s32 arg0)
{
  s32 var_a0;
  s32 var_a1;
  var_a0 = arg0;
  var_a1 = var_a0 < 0xA;
  if (var_a0 == (-1))
  {
    var_a0 = *((s32 *) (((s8 *) (&D_08AF5E18)) + 0x68));
    ;
  }
  if ((var_a0 < 0xA) == 0)
  {
    return func_08805870(var_a0) + 1;
  }
  return 0;
}

}
