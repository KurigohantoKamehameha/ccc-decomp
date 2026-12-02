/* 0x088568B0 — matches SNC 1.2.7503.0 -O2. */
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
int func_08805588();
int func_08856818();
int func_08856860();
int func_0885B2B8();
int func_08873C34();
int func_0888CD5C();
int func_0889C924();
int func_0889C9AC();
int func_088B670C();
int func_088B9400();
int func_088BA844();
int func_08988594();

int func_088568B0(int param_1)

{
  func_088B670C();
  func_088B670C(param_1 + 0x60);
  func_08988594(param_1 + 0xc0,2,0x60,func_088B670C);
  func_088B670C(param_1 + 0x180);
  func_088B670C(param_1 + 0x1e0);
  func_08988594(param_1 + 0x240,2,0x60,func_088B670C);
  func_088B670C(param_1 + 0x300);
  func_088B670C(param_1 + 0x360);
  func_088B670C(param_1 + 0x3c0);
  func_088B670C(param_1 + 0x420);
  func_088B670C(param_1 + 0x480);
  func_08988594(param_1 + 0x4e0,2,0x50,func_088B9400);
  func_088BA844(param_1 + 0x580,0xc0000000,5,0,0);
  func_088BA844(param_1 + 0x5b0,0xc0000000,2,0,0);
  func_08873C34(param_1 + 0x5e0);
  func_08805588(param_1 + 0x710);
  func_08856818(param_1 + 0x720);
  func_08856860(param_1 + 0x730);
  *(undefined4 *)(param_1 + 0x858) = 0;
  *(undefined4 *)(param_1 + 0x854) = 0;
  *(undefined4 *)(param_1 + 0x848) = 0;
  *(undefined4 *)(param_1 + 0x844) = 0;
  *(undefined4 *)(param_1 + 0x840) = 0;
  *(undefined4 *)(param_1 + 0x850) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x84c) = 0xffffffff;
  func_0888CD5C(param_1 + 0x920);
  func_0889C9AC(param_1 + 0x980);
  func_08988594(param_1 + 0xa10,3,0x40,func_0889C924);
  func_0885B2B8(param_1);
  return param_1;
}


