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
int func_088E19DC();
undefined4 func_089A1DF8(int *param_1, uint param_2, int param_3)
{
  int new_var;
  void *pvVar1;
  if ((((*param_1) == 0) || (((uint) param_1[1]) <= param_2)) || ((pvVar1 = func_088E19DC(param_3 << 2), pvVar1 == ((void *) 0x0))))
  {
    return 0;
  }
  *((void **) ((*param_1) + (param_2 * 8))) = pvVar1;
  new_var = param_2 * 8;
  *((int *) (((*param_1) + new_var) + 4)) = param_3;
  return 1;
}
