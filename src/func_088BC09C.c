/* 0x088BC09C — matches SNC 1.2.7503.0 -O2. */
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
int func_08804B88(void);
int func_08804C34(int param_1,undefined4 *param_2);

undefined4 func_088BC09C(int *param_1)

{
  bool bVar1;
  int iVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  undefined4 local_20;
  
  if (param_1 == (int *)0x0) {
    return 0;
  }
  bVar1 = false;
  local_20 = 0;
  iVar2 = func_08804B88();
  iVar5 = 0;
  if (iVar5 < iVar2) {
    do {
      piVar3 = (int *)func_08804C34(iVar5,&local_20);
      if (((piVar3 != (int *)0x0) && (*piVar3 == *param_1)) && (piVar3[1] == param_1[1])) {
        bVar1 = true;
        break;
      }
      iVar5 = iVar5 + 1;
    } while (iVar5 < iVar2);
  }
  uVar4 = 0;
  if (bVar1) {
    uVar4 = local_20;
  }
  return uVar4;
}


