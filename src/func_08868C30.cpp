extern "C" {

typedef int s32;
typedef s32 M2C_UNK;
M2C_UNK Actor_SetHands(s32, s32, s32, M2C_UNK);
s32 func_08866618(s32 *, M2C_UNK);
s32 func_08868C30(s32 *arg0, s32 arg1, s32 arg2, M2C_UNK arg3)
{
  s32 new_var;
  new_var = arg1;
  if (((arg2 | new_var) >= 0) && (func_08866618(arg0, arg3) != 0))
  {
    Actor_SetHands(*arg0, arg1, arg2, 0);
  }
  return 0;
}

}
