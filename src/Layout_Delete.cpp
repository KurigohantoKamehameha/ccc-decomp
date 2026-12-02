extern "C" int Layout_Release(int);
extern "C" int Mem_Free(int);
extern "C" void Layout_Delete(int p0, int p1){ if (p0 == 0) { return; } Layout_Release(p0); if ((p1 & 0x1) == 0) { return; } Mem_Free(p0); return; }
