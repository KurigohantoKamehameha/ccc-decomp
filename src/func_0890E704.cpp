struct Hp { int f0, f4, f8; unsigned char bC, bD; char p[2]; int f10; int f14; void* vt; };
extern "C" char D_08A2D050[];
extern "C" void* Heap_Get(int);
extern "C" void Heap_Free(void*, void*);
extern "C" void func_0890E704(Hp* h, void* p){ Heap_Free(Heap_Get(h->f14), p); }
