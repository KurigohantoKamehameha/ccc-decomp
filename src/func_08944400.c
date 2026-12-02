/* 0x08944400 — matches SNC 1.2.7503.0 -O2. */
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
int func_089441FC(int param_1,uint param_2,int param_3);

void func_08944400(int param_1,undefined4 param_2,undefined1 param_3,undefined4 *param_4,
                  undefined4 *param_5,undefined4 *param_6,undefined4 *param_7)

{
  undefined4 uVar1;
  
  uVar1 = func_089441FC(param_2,param_3,*(byte *)(param_1 + 5) - 1);
  *param_4 = uVar1;
  uVar1 = func_089441FC(param_2,param_3,*(undefined1 *)(param_1 + 5));
  *param_5 = uVar1;
  uVar1 = func_089441FC(param_2,param_3,*(byte *)(param_1 + 5) + 1);
  *param_6 = uVar1;
  uVar1 = func_089441FC(param_2,param_3,*(byte *)(param_1 + 5) + 2);
  *param_7 = uVar1;
  if (*(ushort *)*param_5 == 0) {
    *param_4 = (ushort *)*param_5;
  }
  if (*(ushort *)*param_6 == 0x4000) {
    uVar1 = *param_5;
    *param_6 = uVar1;
    *param_7 = uVar1;
    return;
  }
  if (*(ushort *)*param_7 == 0x4000) {
    *param_7 = (ushort *)*param_6;
  }
  return;
}


