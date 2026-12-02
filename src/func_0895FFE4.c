/* 0x0895FFE4 — matches SNC 1.2.7503.0 -O2. */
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
extern char D_08A1FFE4[1];
int func_088FB5A0();
int func_0890ACB8();
int func_0890AD38();
int func_0898C56C();
int func_0898D2BC();

void func_0895FFE4(undefined4 *param_1,int param_2,undefined4 param_3)

{
  uint *puVar1;
  uint *puVar2;
  undefined1 auStack_110 [256];
  
  puVar2 = (uint *)(param_1[2] + param_2 * 0x6c0);
  if ((puVar2 != (uint *)0x0) && ((*puVar2 & 1) != 0)) {
    func_0898D2BC(auStack_110,0,0xff);
    func_0898C56C(auStack_110,D_08A1FFE4,*param_1,param_3);
    puVar1 = puVar2 + 0x90;
    func_0890ACB8(puVar1);
    func_0890AD38(puVar1,auStack_110);
    func_088FB5A0(puVar2 + 4,puVar1);
  }
  return;
}


