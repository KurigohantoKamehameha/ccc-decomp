/* 0x08956A28 — matches SNC 1.2.7503.0 -O2. */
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
extern int D_08A2B510;
extern int D_08AF0CE0;
int func_08944130();
int func_08948600();
int func_08996A84();
int func_08997078();
int sceGuAlphaFunc();
int sceGuDepthMask();
int sceGuDisable();
void sceGuTexOffset(float u, float v);



void func_08956A28(void)

{
  func_08944130();
  D_08A2B510 = func_08996A84();
  sceGuDisable(0,1);
  sceGuAlphaFunc(7,0,0xff);
  sceGuDisable(1,1);
  sceGuDisable(2,1);
  sceGuDisable(3,0);
  sceGuDisable(4,1);
  sceGuDisable(5,0);
  sceGuDisable(6,0);
  sceGuDisable(7,0);
  sceGuDisable(9,0);
  sceGuDisable(10,0);
  sceGuDisable(0xb,0);
  sceGuDisable(0xc,0);
  sceGuDisable(0xd,0);
  sceGuDisable(0xe,0);
  sceGuDisable(0x15,0);
  sceGuDepthMask(1);
  func_08997078(1);
  sceGuTexOffset(0,0);
  if ((D_08AF0CE0 & 0x10) != 0) {
    func_08948600();
  }
  return;
}


