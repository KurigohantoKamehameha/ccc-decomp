/* 0x08917198 — matches SNC 1.2.7503.0 -O2. */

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
extern int D_08ADFD58;
int func_08916BBC();
int func_089173B4();
int func_089174D0();
int func_08917538();
int func_089175AC();
int sceMpegAvcDecodeStopYCbCr();
int func_08917198(undefined4 param_1, undefined4 *param_2)
{
  int iVar1;
  undefined4 local_20;
  undefined4 local_1c;
  volatile int local_18;
  iVar1 = func_08917538(*param_2);
  if (!iVar1)
  {
    iVar1 = 1;
  }
  else
  {
    func_089173B4(*param_2, &local_20);
    D_08ADFD58 = local_20;
    iVar1 = sceMpegAvcDecodeStopYCbCr(param_1, &D_08ADFD58, &local_18);
    if ((iVar1 == 0) && ((iVar1 = 0, local_18 > 0)))
    {
      func_08916BBC(param_2, &local_1c);
      func_089175AC(*param_2, local_1c);
      func_089174D0(*param_2);
      iVar1 = 0;
    }
  }
  return iVar1;
}

