struct R { void* f0; };
extern "C" void func_088FAAE0(R*);
extern "C" void* Heap_Get(int);
extern "C" void Heap_Free(void*, void*);
extern "C" void func_088FAA88(R* r, int flag){ if (r) { func_088FAAE0(r); if (flag & 1) Heap_Free(Heap_Get(3), r); } }
