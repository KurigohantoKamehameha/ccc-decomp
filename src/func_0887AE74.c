/* 0x0887AE74 — matches SNC 1.2.7503.0 -O2. */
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
#define CONCAT31(a,b) ((unsigned)(((unsigned)(a)<<8)|(unsigned char)(b)))
#define CONCAT13(a,b) ((unsigned)(((unsigned)(a)<<24)|((unsigned)(b)&0xffffff)))
#define CONCAT21(a,b) ((unsigned)(((unsigned)(a)<<8)|(unsigned char)(b)))
#define CONCAT12(a,b) ((unsigned)(((unsigned)(a)<<16)|(unsigned short)(b)))
#define CONCAT211(a,b,c) ((unsigned)(((unsigned)(a)<<16)|((unsigned)(unsigned char)(b)<<8)|(unsigned char)(c)))
#define SUB21(x,n) ((unsigned char)((x)>>((n)*8)))
#define ZEXT12(x) ((unsigned short)(unsigned char)(x))
#define SEXT12(x) ((short)(signed char)(x))
#define CARRY4(a,b) ((unsigned)(a) + (unsigned)(b) < (unsigned)(a))
extern char D_089B6334[1];
extern char D_089B6350[1];
extern char D_089B6358[1];
extern char D_089B6360[1];
extern int D_08A29A48;
int func_088055E8();
int func_088E4790();
int func_088E4B2C();
int func_088E4CD4();
int func_088E4ED8();
int func_088E5170();
int func_088E5858();
int func_0890F160();
int func_0890F250();

void func_0887AE74(int param_1)

{
  uint uVar1;
  uint *puVar2;
  int iVar3;
  
  func_088055E8((void *)(param_1 + 0x1a0),(int)D_089B6334);
  uVar1 = func_088E4790(0x3d,1);
  puVar2 = func_088E5858(1,uVar1,-1,0,0);
  *(uint **)(param_1 + 0x48) = puVar2;
  *(undefined4 *)puVar2[7] = 0x1a;
  iVar3 = func_088E5170(*(int *)(*(int *)(param_1 + 0x48) + 4),D_089B6350);
  func_088E4CD4(*(void **)(*(int *)(param_1 + 0x48) + 4),iVar3,0xe);
  iVar3 = func_088E5170(*(int *)(*(int *)(param_1 + 0x48) + 4),D_089B6358);
  func_088E4CD4(*(void **)(*(int *)(param_1 + 0x48) + 4),iVar3,0xe);
  uVar1 = func_088E4790(0x3e,1);
  puVar2 = func_088E5858(1,uVar1,-1,0,0);
  *(uint **)(param_1 + 0x4c) = puVar2;
  *(undefined4 *)puVar2[7] = 0x1a;
  *(undefined4 *)(param_1 + 0x54) = 0;
  *(undefined4 *)(param_1 + 0x5c) = 0;
  iVar3 = func_088E5170(*(int *)(*(int *)(param_1 + 0x4c) + 4),D_089B6360);
  if (iVar3 != -1) {
    func_088E4B2C(*(void **)(*(int *)(param_1 + 0x4c) + 4),iVar3,0x134);
    func_088E4ED8(*(void **)(*(int *)(param_1 + 0x4c) + 4),iVar3,0,0x134000f);
  }
  func_0890F250(D_08A29A48,param_1);
  func_0890F160(param_1,7);
  return;
}


