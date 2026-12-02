/* 0x088D7B24 — matches SNC 1.2.7503.0 -O2. */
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
extern int D_08A29640;
void func_088D6014(int param_1,uint param_2);
void func_088D6440(char *param_1);
void func_088D9A74(int param_1,uint param_2);
void func_088DA618(int param_1,char param_2);
void func_0893A9B0(uint *param_1);
void func_0895B23C(void);

void func_088D7B24(void)

{
  if (D_08A29640 != 0) {
    func_0895B23C();
    func_088DA618(*(undefined4 *)(D_08A29640 + 0x1c0),0);
    func_088D6440(*(undefined4 *)(D_08A29640 + 0x1c0));
    if (*(int *)(D_08A29640 + 0x1c0) != 0) {
      func_088D6014(*(int *)(D_08A29640 + 0x1c0),3);
      *(undefined4 *)(D_08A29640 + 0x1c0) = 0;
    }
    func_0893A9B0(D_08A29640 + 0xe0);
    func_088D9A74(D_08A29640,3);
    D_08A29640 = 0;
  }
  return;
}


