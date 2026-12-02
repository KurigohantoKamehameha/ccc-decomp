/* 0x088CC63C — matches SNC 1.2.7503.0 -O2. */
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
extern char D_089BCCB8[1];
extern char D_089BCCD8[1];
extern char D_089BCCF8[1];
int func_088E45B0();
int func_088E4790();
int func_088E4AE0();
int func_088E4C00();
void func_088E4E24(int param_1, float * param_2);
int func_088E5674();
int func_088F072C();

void func_088CC63C(void)

{
  int iVar1;
  void *pvVar2;
  float local_20 [4];
  
  local_20[0] = 240.0;
  local_20[1] = 136.0;
  local_20[2] = 0.0;
  func_088E45B0(D_089BCCB8,0x41,(void *)0x1);
  func_088F072C(D_089BCCD8,0x112,0);
  func_088E5674(D_089BCCF8,0x18);
  iVar1 = func_088E4790(0x41,1);
  func_088E4E24(iVar1,local_20);
  pvVar2 = (void *)func_088E4790(0x41,1);
  func_088E4AE0(pvVar2,0x112);
  pvVar2 = (void *)func_088E4790(0x41,1);
  func_088E4C00(pvVar2,0xc);
  return;
}


