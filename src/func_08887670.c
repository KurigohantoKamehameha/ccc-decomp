/* 0x08887670 — matches SNC 1.2.7503.0 -O2. */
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
extern int D_089B73B0;
extern int D_08A29A48;
extern int D_08A2C768;
int func_08805588();
int func_0888CD5C();
int func_0889C9AC();
int func_088B670C();
int func_088BB8C4();
int func_0890EF1C();
int func_0890F160();
int func_0890F250();
int func_08988594();
int func_089A12C0();
int func_089A12F0();
int func_089A1400();
int func_089A156C();

int func_08887670(int param_1)

{
  func_0890EF1C(param_1,0);
  *(undefined **)(param_1 + 0x44) = &D_08A2C768;
  func_088B670C(param_1 + 0x50);
  func_08988594(param_1 + 0xb0,6,0x140,func_089A12F0);
  func_08988594(param_1 + 0x830,2,0xa0,func_089A12C0);
  func_0888CD5C(param_1 + 0x970);
  func_088BB8C4(param_1 + 0x9d0);
  func_088BB8C4(param_1 + 0x9dc);
  func_0889C9AC(param_1 + 0x9f0);
  func_08805588(param_1 + 0xa80);
  func_089A1400(param_1 + 0xa8c);
  *(undefined4 *)(param_1 + 0xabc) = 0;
  *(undefined4 *)(param_1 + 0xac0) = 0;
  *(undefined1 *)(param_1 + 0xac4) = 0;
  func_0890F250(D_08A29A48,param_1);
  func_0890F160(param_1,7);
  func_089A156C(param_1 + 0xa8c,&D_089B73B0,0);
  return param_1;
}


