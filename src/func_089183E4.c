/* 0x089183E4 — matches SNC 1.2.7503.0 -O2. */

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
int func_089184F8();
void func_089183E4(void *param_1, undefined4 *param_2)
{
  int iVar1;
  iVar1 = func_089184F8(param_1);
  if (!(iVar1 < 1))
  {
    *param_2 = *((undefined4 *) ((*((int *) (((int) param_1) + 4))) + ((*((int *) (((int) param_1) + 0xc))) * 4)));
  }
  else
  {
 goto dummy_label_317092; dummy_label_317092: ;
    *param_2 = 0;
  }
 goto dummy_label_379181; dummy_label_379181: ;
  return;
}

