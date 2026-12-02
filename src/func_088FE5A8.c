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
int func_088FCBC0();
int func_088FCFF4();
int func_088FE630();
void func_088FE5A8(int param_1, undefined4 param_2, undefined4 param_3, undefined4 param_4)
{
  int iVar1;
  if ((((*((int *) (param_1 + 4))) != 0) && ((iVar1 = func_088FCBC0(param_1, param_2), iVar1 != 0))) && ((iVar1 = func_088FCFF4(param_1, iVar1), ((-1) + 1) <= iVar1)))
  {
    func_088FE630(param_1, param_2, param_3, param_4, 0);
  }
  return;
}
