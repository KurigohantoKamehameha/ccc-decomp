/* 0x088908B8 — matches SNC 1.2.7503.0 -O2. */
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned short word; typedef unsigned int dword;
#define true 1
#define false 0
#define CONCAT11(a,b) ((unsigned short)(((unsigned)(a)<<8)|(unsigned char)(b)))
#define CONCAT22(a,b) ((unsigned)(((unsigned)(a)<<16)|(unsigned short)(b)))
#define CONCAT44(a,b) ((((unsigned long long)(a))<<32)|(unsigned)(b))
#define SUB41(x,n) ((unsigned char)((x)>>((n)*8)))
#define SUB42(x,n) ((unsigned short)((x)>>((n)*8)))
#define SUB84(x,n) ((unsigned)((x)>>((n)*8)))
#define ZEXT14(x) ((unsigned)(unsigned char)(x))
#define ZEXT24(x) ((unsigned)(unsigned short)(x))
#define SEXT14(x) ((int)(signed char)(x))
#define SEXT24(x) ((int)(short)(x))
#define ZEXT48(x) ((unsigned long long)(unsigned)(x))
#define SEXT48(x) ((long long)(int)(x))
#define CARRY4(a,b) ((unsigned)(a) + (unsigned)(b) < (unsigned)(a))
void func_08890874(int param_1);
undefined4 func_088BBB48(int param_1);

void func_088908B8(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x32c) == 0) {
    *(undefined1 *)(param_1 + 0x340) = 0;
  }
  else if (*(int *)(param_1 + 0x32c) < 0) {
    *(undefined1 *)(param_1 + 0x340) = 0;
    return;
  }
  func_088BBB48(10);
  iVar1 = *(int *)(param_1 + 0x32c) + -1;
  *(int *)(param_1 + 0x32c) = iVar1;
  if (iVar1 < 0) {
    *(undefined4 *)(param_1 + 0x32c) = 0;
    func_08890874(param_1);
  }
  return;
}


