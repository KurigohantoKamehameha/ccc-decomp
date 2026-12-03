typedef unsigned int undefined4;
int memset();
int Vfpu_Mat4Identity();
int memcpy();
undefined4 *Script_Init(undefined4 *param_1)
{
  undefined4 auStack_50[16];
  undefined4 *new_var;
  *param_1 = 0;
  param_1[1] = 0x100;
  param_1[2] = 0;
  param_1[6] = 0;
  param_1[0x1e] = 0;
  param_1[0x12] = 0;
  param_1[0x11] = 0;
  param_1[0x13] = 0;
  param_1[0x1f] = 0;
  param_1[0x22] = 0;
  new_var = param_1 + 0x24;
  param_1[0x21] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[0x35] = 0;
  param_1[0x20] = 0;
  Vfpu_Mat4Identity(auStack_50);
  memcpy(new_var, auStack_50, 0x40);
  param_1[0x34] = 0;
  memset(((0, param_1)) + 0x14, 0, 0x28);
  return param_1;
}
