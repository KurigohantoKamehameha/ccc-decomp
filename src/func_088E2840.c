/* 0x088E2840 — matches SNC 1.2.7503.0 -O2. */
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
int func_088E1C94();
int func_088E2170();
int func_088E240C();
int func_08996FA8();
int sceGuBlendFunc();
int sceGuDisable();

void func_088E2840(int param_1,uint param_2,undefined4 param_3,int param_4)

{
  sceGuDisable(9,1);
  func_08996FA8(param_2 << 0x10 | param_2 << 8 | param_2);
  func_088E1C94(*(undefined4 *)(param_1 + 8),0x100,*(undefined4 *)(param_1 + 4),0x200,0,0);
  func_08996FA8(0xffffffff);
  func_088E1C94(*(undefined4 *)(param_1 + 0xc),0x80,*(undefined4 *)(param_1 + 8),0x100,0,0);
  sceGuDisable(4,1);
  sceGuBlendFunc(0,0,10,0,0);
  func_088E240C(*(undefined4 *)(param_1 + 0xc),0x80,param_3);
  sceGuDisable(4,0);
  func_08996FA8(param_4 << 0x18 | 0xffffff);
  func_088E1C94(*(undefined4 *)(param_1 + 0x10),0x80,*(undefined4 *)(param_1 + 0xc),0x80,0,0);
  sceGuDisable(4,1);
  sceGuDisable(2,1);
  sceGuBlendFunc(0,2,10,0,0xffffffff);
  func_088E2170(*(undefined4 *)(param_1 + 0x10),0x80,*(undefined4 *)(param_1 + 0xc),0x80,1,2);
  sceGuDisable(2,0);
  sceGuBlendFunc(0,2,10,0,0xffffffff);
  func_08996FA8(0xffffffff);
  func_088E1C94(*(undefined4 *)(param_1 + 4),0x200,*(undefined4 *)(param_1 + 0x10),0x80,0,0);
  sceGuDisable(4,0);
  sceGuDisable(9,0);
  return;
}


