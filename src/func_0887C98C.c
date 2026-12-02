/* 0x0887C98C — matches SNC 1.2.7503.0 -O2. */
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
extern int D_08A2C708;
int func_0880559C();
int func_0887BDC0();
int func_0887C93C();
int func_0888CD84();
int func_0889C9E0();
int func_088B6764();
int func_088B94F8();
int func_088E1B34();
int func_0890F004();
int func_08988760();
int func_089A0E98();

void func_0887C98C(int param_1,uint param_2)

{
  if (param_1 != 0) {
    *(undefined **)(param_1 + 0x44) = &D_08A2C708;
    func_0889C9E0(param_1 + 0x61c0,2);
    func_08988760(param_1 + 0x213c,8,0x810,func_0887C93C,0,0);
    func_0887C93C(param_1 + 0x192c,2);
    func_0887BDC0(param_1 + 0x1320,2);
    func_0880559C(param_1 + 0x1314,2);
    func_0888CD84(param_1 + 0x12a0,2);
    func_0888CD84(param_1 + 0x1240,2);
    func_089A0E98(param_1 + 0x1210,2);
    func_08988760(param_1 + 0x1120,3,0x50,func_088B94F8,0,0);
    func_088B94F8(param_1 + 0x10d0,2);
    func_08988760(param_1 + 0xfe0,3,0x50,func_088B94F8,0,0);
    func_08988760(param_1 + 0xef0,3,0x50,func_088B94F8,0,0);
    func_08988760(param_1 + 0xae0,0xd,0x50,func_088B94F8,0,0);
    func_08988760(param_1 + 0x860,8,0x50,func_088B94F8,0,0);
    func_08988760(param_1 + 0x6d0,5,0x50,func_088B94F8,0,0);
    func_08988760(param_1 + 0x450,8,0x50,func_088B94F8,0,0);
    func_08988760(param_1 + 0x1d0,8,0x50,func_088B94F8,0,0);
    func_088B6764(param_1 + 0x170,2);
    func_088B6764(param_1 + 0x110,2);
    func_088B6764(param_1 + 0xb0,2);
    func_088B6764(param_1 + 0x50,2);
    func_0890F004(param_1,0);
    if ((param_2 & 1) != 0) {
      func_088E1B34(param_1);
    }
  }
  return;
}


