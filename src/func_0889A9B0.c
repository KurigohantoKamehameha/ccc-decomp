/* 0x0889A9B0 — matches SNC 1.2.7503.0 -O2. */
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
extern char D_089B8E40[1];
extern char D_089B8E60[1];
extern char D_089B8E84[1];
extern int D_08A29A48;
extern int D_08A2C9B8;
int func_088B670C();
int func_088B67B0();
int func_088B6B50();
int func_088E45B0();
int func_088E5674();
int func_088F072C();
int func_0890EF1C();
int func_0890F160();
int func_0890F250();

int func_0889A9B0(int param_1)

{
  int iVar1;
  int iVar2;
  
  func_0890EF1C(param_1,0);
  iVar2 = param_1 + 0x50;
  *(undefined **)(param_1 + 0x44) = &D_08A2C9B8;
  func_088B670C(iVar2);
  iVar1 = func_088E45B0(D_089B8E40,0x447,1);
  if (((iVar1 != 0) &&
      (iVar1 = func_088E5674(D_089B8E60,0x446), iVar1 != 0)) &&
     (iVar1 = func_088F072C(D_089B8E84,0x146,0), iVar1 != 0)) {
    func_088B67B0(iVar2,0x447,0x446,0x146,1,1);
    func_088B6B50(iVar2,0,1,0);
    func_0890F250(D_08A29A48,param_1);
    func_0890F160(param_1,7);
  }
  return param_1;
}


