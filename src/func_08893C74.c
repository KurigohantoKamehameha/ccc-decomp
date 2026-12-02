/* 0x08893C74 — matches SNC 1.2.7503.0 -O2. */
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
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
extern int D_089B8530;
extern char D_089B8540[1];
extern char D_089B8564[1];
extern int D_08A29338;
extern int D_08A29A48;
extern int D_08A2C898;
int func_088054F8();
int func_08805588();
int func_0880562C();
int func_088B670C();
int func_088B67B0();
int func_088B6F70();
int func_088B87AC();
int func_088E45B0();
int func_0890EF1C();
int func_0890F160();
int func_0890F250();

int func_08893C74(int param_1)

{
  int iVar1;
  undefined **ppuVar2;
  uint uVar3;
  int iVar4;
  
  func_0890EF1C(param_1,0);
  iVar4 = param_1 + 0x50;
  *(undefined **)(param_1 + 0x44) = &D_08A2C898;
  func_088B670C(iVar4);
  *(undefined4 *)(param_1 + 0xb0) = 0;
  *(undefined4 *)(param_1 + 0xb4) = 0;
  func_08805588(param_1 + 0xb8);
  *(undefined1 *)(param_1 + 0xc4) = 0;
  iVar1 = func_088E45B0(D_089B8540,0x4e,1);
  if ((iVar1 == 0) ||
     (iVar1 = func_088054F8(D_089B8564,param_1 + 0xb0,param_1 + 0xb4),
     iVar1 == 0)) {
    return param_1;
  }
  func_0880562C(param_1 + 0xb8,*(undefined4 *)(param_1 + 0xb0),*(undefined4 *)(param_1 + 0xb4));
  func_088B67B0(iVar4,0x4e,0,0x10,1,1);
  uVar3 = 0;
  ppuVar2 = &D_089B8530;
  do {
    func_088B6F70(iVar4,*ppuVar2,ppuVar2[1]);
    uVar3 = uVar3 + 1;
    ppuVar2 = ppuVar2 + 2;
  } while (uVar3 < 2);
  func_088B87AC(iVar4,D_08A29338);
  func_0890F250(D_08A29A48,param_1);
  func_0890F160(param_1,7);
  return param_1;
}


