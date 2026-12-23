extern "C" void* Heap_Get(int); extern "C" void Heap_FreeOrFail(void*, void*);
extern "C" void func_089A4F00(void* p){ Heap_FreeOrFail(Heap_Get(3), p); }
