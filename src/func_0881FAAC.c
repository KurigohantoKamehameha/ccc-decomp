/* 0x0881FAAC — matches SNC 1.2.7503.0 -O2. */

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
int func_08809BA8();
int func_08810C50();
int func_0882025C();
void func_0881FAAC(unsigned int param_1, undefined4 param_2, undefined4 param_3)
{
  int new_var;
  undefined4 uVar1;
  undefined1 auStack_20[16];
  new_var = param_1 + 0x630;
  func_0882025C(param_1, auStack_20);
  uVar1 = func_08809BA8(param_1);
  func_08810C50(new_var, param_3, auStack_20, uVar1);
  return;
}

