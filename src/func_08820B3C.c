/* 0x08820B3C — matches SNC 1.2.7503.0 -O2. */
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
extern char D_089AFD54[1];
extern int D_08A28350;
int func_0890C820();
int func_0890C958();
int func_0898D2BC();
int strcpy();

void func_08820B3C(void)

{
  int iVar2;
  int *piVar1;
  int *piVar3;
  
  D_08A28350 = 0;
  func_0898D2BC(0x8b64458,0,0x500);
  piVar1 = (int *)func_0890C820(D_089AFD54,0,0,0xffffffff,0,0);
  if (piVar1 != (int *)0x0) {
    piVar3 = piVar1;
    iVar2 = *piVar1;
    while (iVar2 != 0) {
      strcpy((char *)(D_08A28350 * 5 + 0x8b64458),(char *)((int)piVar1 + iVar2));
      piVar3 = piVar3 + 1;
      D_08A28350 = D_08A28350 + 1;
      iVar2 = *piVar3;
    }
    func_0890C958(piVar1);
  }
  return;
}


