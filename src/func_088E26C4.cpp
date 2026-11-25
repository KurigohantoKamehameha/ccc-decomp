/* 0x088E26C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Binds the draw and display buffers of a display object (sceGuDrawBufferList, 512 stride). */
extern "C" int D_08A29718; extern "C" void sceGuDrawBufferList(int, void*, int); extern "C" void func_089963E4(void*); extern "C" void func_08996FA8(int);
struct Disp { int a; void* draw; int b, c, d; void* disp; };
extern "C" void func_088E26C4(Disp* d){ sceGuDrawBufferList(D_08A29718, d->draw, 0x200); func_089963E4(d->disp); func_08996FA8(0); }
