/* 0x088A3950 — matches SNC 1.2.7503.0 -O2. */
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
extern int D_089B9F18;
extern int D_089B9F38;
extern char D_089B9F48[1];
extern char D_089B9F68[1];
extern char D_089B9F88[1];
extern int D_08A29AA0;


int func_088E45B0();
int func_088E5674();
int func_088F072C();
int func_08911D38();
int func_089A3694();



extern int D_08B65580[2];
void func_088A3950(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x200) == 0) {
    D_08B65580[0] = 0;
    D_08B65580[1] = 0;
    iVar1 = func_088E45B0(D_089B9F48,0x428,1);
    if (((iVar1 == 0) ||
        (iVar1 = func_088E5674(D_089B9F68,0x428), iVar1 == 0)) ||
       (iVar1 = func_088F072C(D_089B9F88,0x266,0), iVar1 == 0)) {
      func_089A3694(param_1 + 0x1f0,&D_089B9F38,0);
    }
    else {
      func_08911D38(D_08A29AA0,0xd);
      func_089A3694(param_1 + 0x1f0,&D_089B9F18,0);
    }
  }
  return;
}


