extern "C" {

typedef int s32;
s32 func_08823E1C(s32);
s32 func_08823EF8(s32 arg0)
{
  s32 var_s1;
  s32 var_s2;
  var_s2 = -(1 & 0xFFFFFFFFFFFFFFFF);
  var_s1 = 0;
  loop_1:
  if (!(func_08823E1C(var_s1) != arg0))
  {
    var_s2 = var_s1;
  }
  else
  {
    var_s1 += 1;
    if (var_s1 < 0x100)
    {
      goto loop_1;
    }
  }

  return var_s2;
}

}
