extern "C" int func_08805648(int);
extern "C" int Mem_Free(int);
extern "C" void func_0880559C(int p0, int p1){ if (p0 == 0) { return; } func_08805648(p0); if ((p1 & 0x1) == 0) { return; } Mem_Free(p0); return; }
