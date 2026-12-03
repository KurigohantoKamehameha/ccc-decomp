typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined3;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;
typedef long long longlong;
typedef unsigned long long ulonglong;
typedef unsigned char bool;
typedef int code();
typedef unsigned int size_t;
typedef unsigned short word;
typedef unsigned int dword;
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
