typedef unsigned int undefined4;
extern int g_ServantParamTbl;
int func_088240CC();
int memcpy();
undefined4 ServantParam_Copy(void *param_1, unsigned int param_2, undefined4 param_3)
{
  int new_var;
  new_var = 0x46;
  memcpy(param_1, (void *) (g_ServantParamTbl + ((param_2 + (-0x28)) * new_var)), 0x46);
  func_088240CC(param_3, param_1);
  return 1;
}
