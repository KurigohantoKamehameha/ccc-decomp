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
int func_088BC524();
int func_088BCD88();
bool func_088BD140(int *param_1)
{
  int iVar1;
  undefined4 local_10;
  int local_c;
  if (param_1 == ((int *) 0x0))
  {
    return 0;
  }
  iVar1 = func_088BC524((int) param_1);
  if (iVar1 == 1)
  {
    local_10 = 0;
    local_c = 0;
    func_088BCD88(*param_1, param_1[1], &local_10, &local_c);
    return local_c > 1;
  }
  return 0 < param_1[0x15];
}
