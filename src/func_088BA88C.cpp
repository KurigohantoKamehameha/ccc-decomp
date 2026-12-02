extern "C" void Mem_Free(void*);
extern "C" void func_088BA88C(void* p, int flag){ if (p && (flag & 1)) Mem_Free(p); }
