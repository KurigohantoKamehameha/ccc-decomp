/* 0x0894955C — matches SNC 1.2.7503.0 -O2. */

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
int func_0893FDE0();
int memcpy_fast();
void func_0894955C(int param_1)
{
  undefined4 uVar1;
  int new_var;
  undefined1 auStack_20[12];
  new_var = 0x1e;
  *((byte *) (param_1 + 0x23c)) = (*((char *) (param_1 + 0x23c))) | 8;
  if (1)
  {
    memcpy_fast(auStack_20, param_1 + 0xb4, 0xc);
    uVar1 = func_0893FDE0(new_var, auStack_20);
    *((int *) (param_1 + 0x1a4)) = uVar1;
    return;
  }
}

