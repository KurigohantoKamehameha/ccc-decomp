extern "C" int D_08A29718; extern "C" void sceGuDrawBufferList(int, void*, int); extern "C" void sceGuSetAllStatus(void*); extern "C" void func_08996FA8(int);
struct Disp { int a; void* draw; int b, c, d; void* disp; };
extern "C" void func_088E26C4(Disp* d){ sceGuDrawBufferList(D_08A29718, d->draw, 0x200); sceGuSetAllStatus(d->disp); func_08996FA8(0); }
