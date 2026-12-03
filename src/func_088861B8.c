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
int func_088860C0();
int func_088866F4();
undefined4 func_088861B8(undefined4 param_1, undefined4 *param_2)
{
  int iVar1;
  undefined4 auStack_40[6];
  undefined4 auStack_28[5];
  undefined4 local_14;
  undefined4 *new_var;
  iVar1 = func_088860C0(param_1);
  new_var = &local_14;
  if ((iVar1 < 0) || ((iVar1 = func_088866F4(iVar1, auStack_40, auStack_28), iVar1 == 0)))
  {
    return 0;
  }
  *param_2 = *(&local_14);
  return 1;
}
