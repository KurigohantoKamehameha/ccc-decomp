extern "C" void* Heap_Get(int); extern "C" void* Heap_New(void*, unsigned int, int, int, const char*, int); extern "C" const char D_089BE000[];
extern "C" void* func_088E19DC(unsigned int size){ return Heap_New(Heap_Get(3), size, 2, 0x10, D_089BE000, 0x9D); }
