struct H { int a, b; void* h; };
extern "C" void func_088E3E6C(H*); extern "C" void Mem_Free(void*);
extern "C" void func_088E3DE0(H* h, int flag){ if (h) { func_088E3E6C(h); if (flag & 1) Mem_Free(h); } }
