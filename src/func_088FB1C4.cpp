extern "C" void func_088FB21C(void*);
extern "C" void* Heap_Get(int);
extern "C" void Heap_Free(void*, void*);
extern "C" void func_088FB1C4(void* r, int flag){ if (r) { func_088FB21C(r); if (flag & 1) Heap_Free(Heap_Get(3), r); } }
