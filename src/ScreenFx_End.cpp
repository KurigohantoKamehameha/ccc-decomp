extern "C" int g_GuPixelFormat; extern "C" void sceGuDrawBufferList(int, void*, int); extern "C" void sceGuSetAllStatus(void*); extern "C" void func_08996FA8(int);
struct Disp { int a; void* draw; int b, c, d; void* disp; };
extern "C" void ScreenFx_End(Disp* d){ sceGuDrawBufferList(g_GuPixelFormat, d->draw, 0x200); sceGuSetAllStatus(d->disp); func_08996FA8(0); }
