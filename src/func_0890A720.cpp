extern "C" void func_0890A778(void*);
extern "C" void* Heap_Get(int);
extern "C" void Heap_Free(void*, void*);
extern "C" void func_0890A720(void* r, int flag){ if (r) { func_0890A778(r); if (flag & 1) Heap_Free(Heap_Get(3), r); } }
