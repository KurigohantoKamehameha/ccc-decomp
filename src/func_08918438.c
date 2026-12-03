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
extern int D_08AEFDC8;
undefined4 func_08918438(int param_1, int param_2)
{
  unsigned int new_var;
  new_var = 0;
  if (param_2 == (-1))
  {
    param_2 = (*((int *) (param_1 + 0x24))) + D_08AEFDC8;
  }
  *((int *) (param_1 + 0x24)) = param_2;
  *((int *) ((*((int *) (param_1 + 8))) + ((*((int *) (param_1 + 0xc))) * 4))) = param_2;
  return new_var;
}
