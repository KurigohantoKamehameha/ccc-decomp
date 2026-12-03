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
int func_0880D020();
int func_0880D284();
int func_0880D698();
void func_0880B108(void *param_1)
{
  uint uVar1;
  if ((*((uint **) (((int) param_1) + 0x948))) != ((uint *) 0x0))
  {
    uVar1 = *(*((uint **) (((int) param_1) + 0x948)));
    if ((uVar1 & 0x10) != 0)
    {
      func_0880D020(param_1);
 do { } while (0);
      return;
    }
    if ((uVar1 & 0x4000) != 0)
    {
      func_0880D284((int) param_1);
      if (((!uVar1) && (!uVar1)) && (!uVar1))
      {
      }
      return;
    }
    if ((uVar1 & 0x10000) != 0)
    {
      func_0880D698(param_1);
    }
  }
  return;
}
