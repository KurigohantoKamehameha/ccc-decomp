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
void func_088DE4D0(int *param_1, int param_2)
{
  int iVar1;
  int new_var;
  int new_var2;
  int iVar2;
  iVar2 = 0;
  if (iVar2 < param_1[0x125])
  {
    new_var2 = param_2 != 0;
    iVar1 = 0;
    new_var = new_var2;
    do
    {
      iVar2 = iVar2 + 1;
      *((bool *) (((*param_1) + iVar1) + 0x145)) = new_var;
      iVar1 = iVar1 + 0x240;
    }
    while (iVar2 < param_1[0x125]);
  }
  return;
}
