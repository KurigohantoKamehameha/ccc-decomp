/* 0x088AF7F4 — matches SNC 1.2.7503.0 -O2. */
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
extern int D_089BAB08;
extern int D_08A29A48;
extern int D_08A2CB18;
undefined4 * func_088B670C(undefined4 *param_1);
undefined4 * func_0890EF1C(undefined4 *param_1,undefined4 param_2);
void func_0890F160(int param_1,int param_2);
void func_0890F250(int param_1,int param_2);
undefined4 * func_089A3D5C(undefined4 *param_1);
void func_089A3EB4(undefined4 param_1,undefined4 *param_2,undefined1 param_3);

int func_088AF7F4(int param_1)

{
  int iVar1;
  uint uVar2;
  
  func_0890EF1C(param_1,0);
  *(undefined **)(param_1 + 0x44) = &D_08A2CB18;
  func_088B670C(param_1 + 0x50);
  func_088B670C(param_1 + 0xb0);
  func_089A3D5C(param_1 + 0x110);
  *(undefined4 *)(param_1 + 0x128) = 0;
  *(undefined4 *)(param_1 + 300) = 0;
  *(undefined4 *)(param_1 + 0x14c) = 0;
  uVar2 = 0;
  iVar1 = param_1;
  do {
    *(undefined4 *)(iVar1 + 0x130) = 0;
    uVar2 = uVar2 + 1;
    iVar1 = iVar1 + 4;
  } while (uVar2 < 7);
  func_0890F250(D_08A29A48,param_1);
  func_0890F160(param_1,2);
  func_089A3EB4(param_1 + 0x110,&D_089BAB08,0);
  return param_1;
}


