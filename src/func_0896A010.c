/* 0x0896A010 — matches SNC 1.2.7503.0 -O2. */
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
extern int D_08A29AA0;
int func_08804890();
int func_08806A64();
int func_08911E64();
int func_08969DC4();
int func_08969E98();

undefined4 func_0896A010(uint param_1,uint param_2,undefined4 param_3)

{
  int zv_ = 0;
  int iVar1;
  undefined4 uVar2;
  
  if ((param_1 & param_2) == 0xffffffff) {
    func_08806A64(param_3);
    uVar2 = 2;
  }
  else {
    iVar1 = func_08804890(param_1,param_2,param_3);
    if (iVar1 == 2) {
      uVar2 = func_08969E98(param_1,param_2,1);
    }
    else {
      uVar2 = func_08969E98(param_1,param_2,0);
    }
  }
  func_08969DC4(param_1,param_2,param_3);
  func_08911E64(D_08A29AA0,0x17,zv_,0,0x7f,0x40);
  return uVar2;
}


