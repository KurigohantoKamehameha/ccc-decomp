/* 0x088CBAF4 — matches SNC 1.2.7503.0 -O2. */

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
typedef unsigned short word;
typedef unsigned int dword;
extern int D_08A29A48;
void func_0888CDD4(undefined4 param_1);
void func_088B81F8(undefined4 param_1, undefined4 param_2);
void func_088B8848(int *param_1, undefined4 param_2);
int func_088E4790(int param_1, int param_2);
uint *func_088E5858(uint param_1, uint param_2, int param_3, uint param_4, int param_5);
void func_0890F160(int param_1, int param_2);
void func_0890F1EC(int param_1, undefined1 param_2);
void func_0890F250(int param_1, int param_2);
void func_088CBAF4(int param_1)
{
  undefined4 uVar1;
  int new_var;
  int iVar2;
  uVar1 = func_088E4790(0x33, 1);
  iVar2 = func_088E5858(1, uVar1, 0xffffffff, 0, 0);
  new_var = 0x18;
  *((int *) (param_1 + 0x4c)) = iVar2;
  *(*((undefined4 **) (iVar2 + 0x1c))) = new_var;
  iVar2 = param_1 + 0x50;
  func_0888CDD4(iVar2);
  func_088B8848(iVar2, *((undefined4 *) ((*((int *) ((*((int *) ((*((int *) (param_1 + 0x4c))) + 4))) + 0x88))) + 0x10)));
  func_088B81F8(iVar2, *((undefined4 *) ((*((int *) ((*((int *) (param_1 + 0x4c))) + 4))) + 0xd0)));
  func_0890F250(D_08A29A48, param_1);
  func_0890F160(param_1, 4);
  func_0890F1EC(param_1, 0);
  return;
}

