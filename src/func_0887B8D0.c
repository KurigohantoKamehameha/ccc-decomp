/* 0x0887B8D0 — matches SNC 1.2.7503.0 -O2. */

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
extern char D_089B6420[1];
extern int D_08A289B0;
int func_0890D4E0();
int func_0890E15C();
int func_0898C56C();
void func_0887B8D0(void)
{
  undefined **ppuVar1;
  int iVar2;
  char *new_var;
  undefined1 auStack_110[256];
  iVar2 = 0;
  new_var = D_089B6420;
  ppuVar1 = &D_08A289B0;
  do
  {
    func_0898C56C(auStack_110, new_var, *ppuVar1);
    func_0890E15C(auStack_110);
    func_0890D4E0(auStack_110);
    iVar2 = iVar2 + 1;
    ppuVar1 = ppuVar1 + 1;
  }
  while (iVar2 < 5);
  return;
}

