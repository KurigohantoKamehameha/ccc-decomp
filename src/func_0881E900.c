typedef unsigned int undefined4;
typedef unsigned int uint;
undefined4 func_0893A7B8(int param_1, int *param_2);
undefined4 Script_LoadFile(int param_1, undefined4 param_2);
undefined4 func_0881E900(int param_1, uint *param_2, undefined4 param_3)
{
  unsigned char new_var;
  if (param_1 == 0)
  {
    Script_LoadFile(param_2, param_3);
    return 1;
  }
  new_var = (!param_3) && (!param_3);
  if (new_var && (!(param_3 & 0xFFFFu)))
  {
  }
  func_0893A7B8(param_2, *((undefined4 *) (param_1 + 0x14)));
  *param_2 = 2 | (*param_2);
  return 1;
}
