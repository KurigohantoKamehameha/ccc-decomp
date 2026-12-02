/* 0x088755DC — matches SNC 1.2.7503.0 -O2. */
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
extern int D_089B4F38;
extern int D_08A29A48;
extern int D_08A2C618;
int func_08805588();
int func_08873C34();
int func_08874024();
int func_0887402C();
int func_088740C8();
int func_0888CD5C();
int func_0889C9AC();
int func_088B670C();
int func_088B9400();
int func_088BB8C4();
int func_0890EF1C();
int func_0890F160();
int func_0890F250();
int func_08988594();
int func_089A05AC();
int func_089A071C();

int func_088755DC(int param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  
  func_0890EF1C(param_1,0);
  *(undefined **)(param_1 + 0x44) = &D_08A2C618;
  func_088B670C(param_1 + 0x50);
  func_08988594(param_1 + 0xb0,5,0x50,func_088B9400);
  func_08988594(param_1 + 0x240,2,0x50,func_088B9400);
  func_08988594(param_1 + 0x2e0,2,0x50,func_088B9400);
  func_08988594(param_1 + 0x380,2,0x50,func_088B9400);
  func_08988594(param_1 + 0x420,6,0x50,func_088B9400);
  func_08988594(param_1 + 0x600,6,0x50,func_088B9400);
  func_08988594(param_1 + 0x7e0,2,0x50,func_088B9400);
  func_0888CD5C(param_1 + 0x880);
  func_088BB8C4(param_1 + 0x8e0);
  func_089A05AC(param_1 + 0x8ec);
  func_08805588(param_1 + 0x91c);
  func_0889C9AC(param_1 + 0x930);
  iVar1 = param_1 + 0x9c0;
  func_08873C34(iVar1);
  *(undefined4 *)(param_1 + 0xaf0) = 0;
  *(undefined4 *)(param_1 + 0xaf4) = param_2;
  *(undefined4 *)(param_1 + 0xaf8) = param_3;
  *(undefined4 *)(param_1 + 0xafc) = 4;
  *(undefined1 *)(param_1 + 0xb00) = 0;
  *(undefined4 *)(param_1 + 0xb04) = 0;
  func_0890F250(D_08A29A48,param_1);
  func_0890F160(param_1,7);
  func_08874024(iVar1,1);
  func_0887402C(iVar1,1);
  func_088740C8(iVar1,1);
  func_089A071C(param_1 + 0x8ec,&D_089B4F38,0);
  return param_1;
}


