/* 0x08842870 — matches SNC 1.2.7503.0 -O2. */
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


undefined4 func_08842870(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = 0;
  iVar2 = 0;
  switch(*(undefined4 *)(param_1 + 0x50)) {
  case 9:
    iVar2 = *(int *)(*(int *)(param_1 + 0x1138) + 0x2c);
    break;
  case 10:
    iVar2 = *(int *)(*(int *)(param_1 + 0x1138) + 0x30);
    break;
  case 0xc:
    iVar2 = *(int *)(*(int *)(param_1 + 0x1138) + 0x38);
    break;
  case 0xd:
    iVar2 = *(int *)(*(int *)(param_1 + 0x1138) + 0x3c);
    break;
  case 0xf:
    iVar2 = *(int *)(*(int *)(param_1 + 0x1138) + 0x44);
    break;
  case 0x10:
    iVar2 = *(int *)(*(int *)(param_1 + 0x1138) + 0x48);
  }
  iVar2--;
  if ((iVar2 > 0) && (iVar2 == *(int *)(param_1 + 0x98))) {
    uVar1 = 1;
  }
  return uVar1;
}


