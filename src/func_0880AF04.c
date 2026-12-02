/* 0x0880AF04 — matches SNC 1.2.7503.0 -O2. */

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
extern char D_089A8128[1];
extern char D_089A8138[1];
extern char D_089A8148[1];
extern char D_089A8158[1];
extern char D_089A8168[1];
extern char D_089A8178[1];
extern char D_089A8188[1];
int func_088FD8D0();
void func_0880AF04(int param_1, uint param_2, int param_3)
{
  char *local_20[7];
  local_20[0] = D_089A8128;
  local_20[1] = D_089A8138;
  local_20[2] = D_089A8148;
  local_20[3] = D_089A8158;
  local_20[4] = D_089A8168;
  local_20[5] = D_089A8178;
  local_20[6] = D_089A8188;
  if (param_2 < 7)
  {
    func_088FD8D0(param_1 + 0x3f0, local_20[param_2], (unsigned char) (param_3 != 0));
  }
  return;
}

