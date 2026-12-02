extern "C" int func_088B94F8(void*, int);
extern "C" int Mem_Free(int);
extern "C" void func_089A13A4(int p0, int p1){ if (!(p0 == 0)) { func_088B94F8(((char*)p0 + 80), 0x2); func_088B94F8((void*)p0, 0x2); if (!((p1 & 0x1) == 0)) { Mem_Free(p0); } } return; }
