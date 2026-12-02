extern "C" void* Mem_New(unsigned int);
extern "C" void* func_088E104C(void*);
extern "C" void* D_08A296E8;
extern "C" void func_088E116C(void){ void* r = 0; void* p = Mem_New(0xA0); if (p) { func_088E104C(p); r = p; } D_08A296E8 = r; }
