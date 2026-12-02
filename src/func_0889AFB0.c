/* 0x0889AFB0 — matches SNC 1.2.7503.0 -O2. */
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
extern int D_08A2C9E8;
void func_0880559C(int param_1,uint param_2);
void func_08873DCC(int param_1,uint param_2);
void func_0888CD84(int param_1,uint param_2);
void func_088B6764(int param_1,uint param_2);
void func_088B9808(int param_1,uint param_2);
void func_088B9860(char *param_1);
void func_088BA88C(int param_1,uint param_2);
void func_088E1B34(undefined4 param_1);
void func_0890F004(undefined4 *param_1,uint param_2);
void func_089A2CBC(int param_1,uint param_2);

void func_0889AFB0(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(undefined **)(param_1 + 0x44) = &D_08A2C9E8;
    func_088B9860(param_1 + 0x2ba);
    if (*(code **)(param_1 + 0x2ac) != (code *)0x0) {
      (**(code **)(param_1 + 0x2ac))();
      *(undefined4 *)(param_1 + 0x2ac) = 0;
    }
    func_088B9808(param_1 + 0x2ba,2);
    func_08873DCC(param_1 + 0x170,2);
    func_089A2CBC(param_1 + 0x14c,2);
    func_0880559C(param_1 + 0x140,2);
    func_088BA88C(param_1 + 0x110,2);
    func_0888CD84(param_1 + 0xb0,2);
    func_088B6764(param_1 + 0x50,2);
    func_0890F004(param_1,0);
    if ((param_2 & 1) != 0) {
      func_088E1B34(param_1);
    }
  }
  return;
}


