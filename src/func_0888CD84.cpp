extern "C" int Layout_Delete(int, int);
extern "C" int Mem_Free(int);
extern "C" void func_0888CD84(int p0, int p1){ if (p0 == 0) { return; } Layout_Delete(p0, 0x2); if ((p1 & 0x1) == 0) { return; } Mem_Free(p0); return; }
