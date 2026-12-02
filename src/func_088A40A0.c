/* 0x088A40A0 — matches SNC 1.2.7503.0 -O2. */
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
uint func_088057A0(uint param_1);

bool func_088A40A0(undefined4 param_1)

{
  int iVar1;
  
  switch(param_1) {
  case 0:
    iVar1 = func_088057A0(0x4e);
    return iVar1 != 0;
  case 1:
    iVar1 = func_088057A0(0x4f);
    return iVar1 != 0;
  case 2:
    iVar1 = func_088057A0(0x50);
    return iVar1 != 0;
  case 3:
    iVar1 = func_088057A0(0x51);
    return iVar1 != 0;
  case 4:
    iVar1 = func_088057A0(0x53);
    return iVar1 != 0;
  case 5:
    iVar1 = func_088057A0(0x52);
    return iVar1 != 0;
  case 6:
    iVar1 = func_088057A0(0x54);
    return iVar1 != 0;
  case 7:
    iVar1 = func_088057A0(0x56);
    return iVar1 != 0;
  case 8:
    iVar1 = func_088057A0(0x57);
    return iVar1 != 0;
  default:
    return false;
  }
}


