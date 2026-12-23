typedef unsigned int undefined4;
extern int g_ServantParamTbl;
int ServantParam_SetLevel();
int memcpy();
undefined4 ServantParam_Copy(void *param_1, unsigned int param_2, undefined4 param_3)
{
  int new_var;
  new_var = 0x46;
  memcpy(param_1, (void *) (g_ServantParamTbl + ((param_2 + (-0x28)) * new_var)), 0x46);
  ServantParam_SetLevel(param_3, param_1);
  return 1;
}
