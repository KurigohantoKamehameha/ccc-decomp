typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined3; typedef unsigned int undefined4; typedef unsigned long long undefined8;
typedef unsigned char byte; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned int uint;
typedef unsigned long ulong; typedef long long longlong; typedef unsigned long long ulonglong;
typedef unsigned char bool; typedef int code(); typedef unsigned int size_t; typedef unsigned short word; typedef unsigned int dword;
extern int D_089BE070;
int sceGuFrontFace();
int sceGuShadeModel();
int sceGuTexMode();
int sceGuAlphaFunc();
int sceGuBlendFunc();
int sceGuColorMaterial();
int sceGuSetStatus();
int sceGuEnable();
int sceGuScissor();
int sceGuSetDither();
int sceGuTexFilter();
int sceGuTexFunc();
int sceGuTexMapMode();
void sceGuTexOffset(float u, float v);
int sceGuTexWrap();

void Gfx_ResetState(void)

{
  sceGuEnable(4);
  sceGuScissor(0,0,0x1e0,0x110);
  sceGuSetStatus(2,1);
  sceGuEnable(9);
  sceGuShadeModel(1);
  sceGuSetDither((uint *)&D_089BE070);
  sceGuEnable(6);
  sceGuColorMaterial(0xb);
  sceGuFrontFace(1);
  sceGuEnable(5);
  sceGuTexMode(1,1,0,0);
  sceGuTexFilter(5,1);
  sceGuTexFunc(0,1);
  sceGuTexWrap(0,0);
  sceGuTexMapMode(0,0,0);
  sceGuBlendFunc(0,2,3,0,0);
  sceGuSetStatus(0x15,1);
  sceGuAlphaFunc(6,0,0xff);
  sceGuEnable(0);
  sceGuTexOffset(0,0);
  return;
}
