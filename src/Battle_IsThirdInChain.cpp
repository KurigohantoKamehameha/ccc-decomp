extern "C" {

typedef int s32;
typedef signed char s8;
s32 Battle_IsThirdInChain(s32 arg0, s32 arg1)
{
  int new_var;
  s32 var_a0;
  var_a0 = (*((s32 *) (((s8 *) (arg0 + (arg1 * 0x10C))) + 0x1D4))) - 1;
  new_var = 0;
  if (var_a0 < new_var)
  {
    var_a0 = new_var;
  }
  return (var_a0 % 3) >= 2;
}

}
