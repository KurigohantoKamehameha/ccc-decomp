/* 0x0887944C — matches SNC 1.2.7503.0 -O2. */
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
extern int D_089B5388;
extern int D_08A29A48;
extern int D_08A2C678;
undefined4 * func_08805588(undefined4 *param_1);
undefined4 func_08878F40(undefined4 param_1);
undefined4 func_0888CD5C(undefined4 param_1);
void func_08893FE4(int param_1);
undefined4 * func_088B670C(undefined4 *param_1);
undefined4 * func_088B9400(undefined4 *param_1);
undefined4 * func_0890EF1C(undefined4 *param_1,undefined4 param_2);
void func_0890F160(int param_1,int param_2);
void func_0890F250(int param_1,int param_2);
undefined4 * func_089A0B20(undefined4 *param_1);
void func_089A0C98(undefined4 param_1,undefined4 *param_2,undefined1 param_3);

int func_0887944C(int param_1)

{
  func_0890EF1C(param_1,0);
  *(undefined **)(param_1 + 0x44) = &D_08A2C678;
  func_088B670C(param_1 + 0x50);
  func_088B9400(param_1 + 0xb0);
  func_089A0B20(param_1 + 0x100);
  func_0888CD5C(param_1 + 0x140);
  *(undefined4 *)(param_1 + 0x1a0) = 0;
  func_08878F40(param_1 + 0x1a4);
  func_08805588(param_1 + 0x1c4);
  *(undefined4 *)(param_1 + 0x1d0) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x1d4) = 0;
  func_0890F250(D_08A29A48,param_1);
  func_0890F160(param_1,7);
  func_089A0C98(param_1 + 0x100,&D_089B5388,0);
  func_08893FE4(1);
  return param_1;
}


