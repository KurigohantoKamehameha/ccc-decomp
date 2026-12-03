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
int BgField_Get();
undefined4 func_08964858(float param_1, void *param_2, float *param_3);
undefined4 func_08961A10(float *param_1)
{
  void *pvVar1;
  double new_var3;
  void *new_var2;
  undefined4 uVar2;
  pvVar1 = (new_var2 = (void *) BgField_Get());
  new_var3 = 4.0;
  if (pvVar1 == ((void *) 0x0))
  {
 do { } while (0); return 0xffffffff;
  }
  uVar2 = new_var3;
  uVar2 = func_08964858(uVar2, pvVar1, param_1);
  return uVar2;
}
