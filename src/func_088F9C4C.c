/* 0x088F9C4C — matches SNC 1.2.7503.0 -O2. */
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
extern int D_08B6B3C0;
void func_0899699C(uint param_1);
undefined4 func_08996A84(void);
void func_08997078(undefined4 param_1);
void func_08997110(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4);
void sceGuAmbient(uint param_1);
void sceGuBlendFunc(int param_1,uint param_2,int param_3,uint param_4,uint param_5);
void sceGuDepthMask(uint param_1);
void sceGuEnable(uint param_1);
void sceGuTexFilter(uint param_1,int param_2);
void sceGuTexFunc(uint param_1,int param_2);
void sceGuTexMapMode(uint param_1,uint param_2,int param_3);
void sceGuTexProjMapMode(uint param_1);
void sceGuTexWrap(uint param_1,int param_2);



void func_088F9C4C(void)

{
  D_08B6B3C0 = func_08996A84();
  sceGuEnable(1);
  sceGuTexFilter(1,1);
  func_08997078(0);
  sceGuTexWrap(1,1);
  sceGuEnable(0);
  sceGuEnable(4);
  func_0899699C(5);
  func_0899699C(6);
  func_0899699C(7);
  sceGuDepthMask(1);
  sceGuBlendFunc(2,2,10,0,0xffffffff);
  sceGuTexFunc(0,0);
  func_08997110(1,0,0,0);
  sceGuTexMapMode(1,0,0);
  sceGuTexProjMapMode(0);
  sceGuAmbient(0xff9b9b9b);
  return;
}


