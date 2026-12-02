/* 0x088D6F68 — matches SNC 1.2.7503.0 -O2. */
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
undefined4 func_08872770(undefined4 param_1);
undefined4 func_088F072C(undefined4 param_1,undefined4 param_2,undefined1 param_3);

void func_088D6F68(int param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  if (*(int *)(param_1 + 0x2cd8) < 0xf) {
    iVar4 = 0;
    iVar3 = 0;
    iVar2 = param_1;
    do {
      iVar3 = iVar3 + 1;
      if (*(int *)(iVar2 + 0x20bc) < 0) break;
      iVar4 = iVar4 + 1;
      iVar2 = iVar2 + 8;
    } while (iVar3 < 0xf);
    uVar1 = func_08872770(param_2);
    iVar2 = param_1 + iVar4 * 8;
    *(undefined4 *)(iVar2 + 0x20bc) = uVar1;
    *(undefined4 *)(iVar2 + 0x20c0) = param_3;
    func_088F072C(param_2,uVar1,0);
    *(int *)(param_1 + 0x2cd8) = *(int *)(param_1 + 0x2cd8) + 1;
  }
  return;
}


