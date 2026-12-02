/* 0x0880B2CC — matches SNC 1.2.7503.0 -O2. */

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
extern char D_089A8238[1];
extern char D_089A8244[1];
extern char D_089A8250[1];
int func_088FD8D0();
void func_0880B2CC(int param_1, uint param_2, int param_3)
{
  char *local_10[3];
  int new_var;
  local_10[0] = D_089A8238;
  local_10[1] = D_089A8244;
  local_10[2] = D_089A8250;
  if (param_2 < 3)
  {
    func_088FD8D0((uint *) (param_1 + 0x3f0), local_10[param_2], (param_3 != (new_var = 0)) & 0xFF);
  }
  return;
}

