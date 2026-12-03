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
void func_088D9104(int param_1, int param_2, undefined4 param_3, undefined4 param_4)
{
  int iVar1;
  int new_var;
  int iVar2;
  int iVar3;
  iVar3 = *((int *) (param_1 + 0x80));
  iVar2 = 0;
  if (iVar3 < 10)
  {
    if (iVar2 < iVar3)
    {
      iVar1 = param_1;
      do
      {
        iVar2 = iVar2 + 1;
        if ((*((int *) (iVar1 + 8))) == param_2)
        {
          return;
        }
        iVar1 = iVar1 + 0xc;
      }
      while (iVar2 < iVar3);
    }
    iVar2 = param_1 + (iVar3 * 0xc);
    *((int *) (iVar2 + 8)) = param_2;
    *((undefined4 *) (iVar2 + 0xc)) = param_3;
    new_var = iVar3 + 1;
    *((undefined4 *) (iVar2 + 0x10)) = param_4;
    *((int *) (param_1 + 0x80)) = new_var;
  }
  return;
}
