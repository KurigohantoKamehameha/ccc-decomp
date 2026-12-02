extern "C" void* Heap_Get(int); extern "C" void Heap_Free(void*, void*);
extern "C" void Mem_Free(void* p){ Heap_Free(Heap_Get(3), p); }
