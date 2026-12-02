extern "C" void Mem_Free(void*);
extern "C" void func_08894710(void* p, int flag){ if (p && (flag & 1)) Mem_Free(p); }
