/* 0x08861BF8 — matches SNC 1.2.7503.0 -O2. */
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
uint func_0886250C(undefined4 *param_1,uint param_2,uint param_3);

undefined4
func_08861BF8(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4,int param_5,
             undefined4 param_6,undefined4 param_7,undefined4 param_8,undefined4 uStackX_0)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 uVar4;
  
  iVar1 = func_0886250C(param_1,param_2,param_7);
  iVar2 = func_0886250C(param_1,param_4,param_8);
  iVar3 = func_0886250C(param_1,param_6,uStackX_0);
  uVar4 = 0;
  if (param_3 == 0) {
    if (iVar1 != 0 || iVar2 != 0) {
      if (param_5 == 0) {
        uVar4 = 1;
      }
      else if ((param_5 == 1) && (iVar3 != 0)) {
        uVar4 = 1;
      }
    }
  }
  else if (((param_3 == 1) && (iVar1 != 0)) && (iVar2 != 0)) {
    if (param_5 == 0) {
      uVar4 = 1;
    }
    else if ((param_5 == 1) && (iVar3 != 0)) {
      uVar4 = 1;
    }
  }
  return uVar4;
}


