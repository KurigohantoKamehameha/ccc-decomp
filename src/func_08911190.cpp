/* 0x08911190 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" {
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
 typedef int code(...); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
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
extern int D_08A29A98;
int func_089115C0(...);
int func_0899B81C(...);
int func_0899B93C(...);

void func_08911190(int param_1,uint param_2)

{
  int iVar1;
  
  iVar1 = func_089115C0(param_1);
  if (iVar1 != -1) {
    iVar1 = iVar1 * 0x2c;
    func_0899B81C(*(uint *)(D_08A29A98 + iVar1 + 0x18),param_2);
    func_0899B93C(*(uint *)(D_08A29A98 + iVar1 + 0x18),param_2);
    *(char *)(D_08A29A98 + iVar1 + 0x30) = (char)param_2;
  }
  return;
}


}

