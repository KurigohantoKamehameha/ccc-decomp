/* 0x0887D59C — matches SNC 1.2.7503.0 -O2. */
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
uint func_088057A0(uint param_1);
undefined4 func_088866F4(undefined4 param_1,undefined4 *param_2,undefined4 *param_3);

undefined4 func_0887D59C(undefined4 param_1,undefined4 param_2)

{
  int iVar1;
  int iVar2;
  int local_40 [12];
  
  local_40[0] = -1;
  local_40[1] = 0xffffffff;
  local_40[2] = 0xffffffff;
  local_40[3] = 0xffffffff;
  local_40[4] = 0xffffffff;
  local_40[5] = 0xffffffff;
  local_40[6] = 0xffffffff;
  local_40[7] = 0xffffffff;
  local_40[8] = 0xffffffff;
  local_40[9] = 0xffffffff;
  local_40[10] = 0xffffffff;
  local_40[0xb] = 0xffffffff;
  iVar1 = func_088866F4(param_2,local_40,local_40 + 6);
  if (iVar1 != 0) {
    iVar2 = local_40[0] + -1;
    iVar1 = func_088057A0(local_40[0]);
    if (iVar1 != 0) {
      return 1;
    }
    iVar1 = func_088057A0(iVar2);
    if (iVar1 != 0) {
      return 1;
    }
  }
  return 0;
}


