extern "C" int Layout_Dtor(int, int);
extern "C" int Layout_Delete(int, int);
extern "C" int func_0880559C(int, int);
extern "C" int Mem_Free(int);
extern "C" void func_08873DCC(int p0, int p1){ if (p0 == 0) { return; } Layout_Dtor((p0 + 112), 0x2); Layout_Delete((p0 + 16), 0x2); func_0880559C(p0, 0x2); if ((p1 & 0x1) == 0) { return; } Mem_Free(p0); return; }
