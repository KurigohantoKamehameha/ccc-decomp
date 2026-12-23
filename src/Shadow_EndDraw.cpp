extern "C" void sceGuDepthMask(int);
extern "C" void sceGuTexMapMode(int, int, int);
extern "C" void sceGuSetAllStatus(int);
extern "C" int D_08B6B3C0;
extern "C" void Shadow_EndDraw(void){ sceGuDepthMask(0); sceGuTexMapMode(0, 0, 0); sceGuSetAllStatus(D_08B6B3C0); }
