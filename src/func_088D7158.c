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
int func_088F2840();
void func_088D7158(int param_1, int param_2, undefined4 param_3)
{
  void *pvVar1;
  int iVar2;
  int iVar3;
  if ((*((int *) (param_1 + 0x2cec))) < 10)
  {
    iVar2 = 0;
    iVar3 = param_1;
    do
    {
      iVar2 = iVar2 + 1;
      if ((*((int *) (iVar3 + 0x2b40))) == 0)
      {
        pvVar1 = func_088F2840(param_2);
        *((void **) (iVar3 + 0x2b40)) = pvVar1;
        if (pvVar1 == ((void *) 0x0))
        {
          return;
        }
        iVar2 = *((int *) (param_1 + 0x2cec));
        *((undefined4 *) (iVar3 + 0x2b44)) = param_3;
        *((int *) (param_1 + 0x2cec)) = iVar2 + 1;
        if ((param_2 && param_2) && param_2)
        {
        }
        return;
      }
      iVar3 = iVar3 + 8;
    }
    while (iVar2 < 10);
  }
  return;
}
