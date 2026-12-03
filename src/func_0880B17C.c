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
int rand();
int func_0880B17C(void)
{
  int iVar1;
  unsigned short new_var;
  iVar1 = rand();
  return ((new_var = (((iVar1 * 0x343fd) + 0x269ec3U) >> 0x10) & 0x7fff) % 0x1e) + 0x5a;
}
