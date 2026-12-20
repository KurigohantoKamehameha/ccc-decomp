extern "C" char D_089BE520[];
extern "C" void* Heap_Get(int);
extern "C" void* Heap_NewTagged(void*, unsigned int, int, int, const char*, int);
extern "C" void* func_088FB470(void* x, unsigned int size){ return Heap_NewTagged(Heap_Get(3), size, 0x23, 0x10, D_089BE520, 0x38F); }
