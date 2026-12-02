/* 0x0883DDAC — matches SNC 1.2.7503.0 -O2. */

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
void func_088FB654(float param_1, uint *param_2, int param_3, int param_4, volatile int param_5, char param_6);
void func_0883DDAC(unsigned int *param_1, int param_2, unsigned char param_3)
{
  uint *puVar1;
  if (((undefined4 *) (*param_1)) != ((undefined4 *) 0x0))
  {
    puVar1 = *((uint **) (*param_1));
    if (puVar1 != ((uint *) 0x0))
    {
      func_088FB654(0.0, puVar1, 0, param_2, param_3 != '\0', '\x01');
    }
  }
  return;
}

