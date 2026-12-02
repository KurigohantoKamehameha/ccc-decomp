struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" char D_08A2D050[];
extern "C" char D_089BE770[];
extern "C" void* Heap_Get(int);
extern "C" void* Heap_New(void*, unsigned int, int, int, const char*, int);
extern "C" void* func_0890E6B0(Hp* h, unsigned int size){ return Heap_New(Heap_Get(h->f14), size, 3, h->f10, D_089BE770, 0x120); }
