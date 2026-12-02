extern "C" int func_088B69F4(int);
extern "C" int Mem_Free(int);
extern "C" void func_088B6764(int p0, int p1){ if (p0 == 0) { return; } func_088B69F4(p0); if ((p1 & 0x1) == 0) { return; } Mem_Free(p0); return; }
