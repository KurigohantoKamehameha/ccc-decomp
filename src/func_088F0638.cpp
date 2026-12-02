extern "C" void Mem_Free(void*);
extern "C" void func_088F0638(void* p, int flag){ if (p && (flag & 1)) Mem_Free(p); }
