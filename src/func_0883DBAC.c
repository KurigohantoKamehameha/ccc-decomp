/* 0x0883DBAC — matches SNC 1.2.7503.0 -O2. */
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
undefined4 * func_088F7EEC(undefined4 param_1,char param_2);
void func_088FB4EC(int param_1,int param_2);

undefined4 func_0883DBAC(int *param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  if (param_2 != 0) {
    iVar1 = func_088F7EEC(param_2,0);
    param_1[1] = iVar1;
    if ((*param_1 != 0) && (iVar1 = param_1[1], iVar1 != 0)) {
      iVar3 = 0;
      iVar2 = 0;
      if (iVar3 < *(int *)(iVar1 + 8)) {
        do {
          func_088FB4EC(*(undefined4 *)*param_1,*(int *)(iVar1 + 4) + iVar2);
          iVar1 = param_1[1];
          iVar3 = iVar3 + 1;
          iVar2 = iVar2 + 8;
        } while (iVar3 < *(int *)(iVar1 + 8));
      }
      return 1;
    }
  }
  return 0;
}


