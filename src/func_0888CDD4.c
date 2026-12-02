/* 0x0888CDD4 — matches SNC 1.2.7503.0 -O2. */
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
void func_088B67B0(int *param_1,int param_2,int param_3,int param_4,undefined1 param_5,char param_6);
void func_088B6BD0(int *param_1,undefined4 param_2,undefined1 param_3,undefined1 param_4);
undefined4 func_088B6F2C(undefined4 param_1,int param_2,undefined4 param_3);
void func_088B81F8(undefined4 param_1,undefined4 param_2);
void func_088B8848(int *param_1,undefined4 param_2);

void func_0888CDD4(undefined4 param_1)

{
  func_088B67B0(param_1,0x40a,0x40a,0x134,0,0);
  func_088B6F2C(param_1,0,0x134000f);
  func_088B6BD0(param_1,0,1,0);
  func_088B81F8(param_1,0);
  func_088B8848(param_1,0xe);
  return;
}


