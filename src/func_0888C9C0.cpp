extern "C" char Layout_Delete[];
extern "C" int func_08988760(int, int, int, void*, int, int);
extern "C" int Mem_Free(int);
extern "C" void func_0888C9C0(int p0, int p1){ if (p0 == 0) { return; } func_08988760(p0, 0x3, 0x60, (&Layout_Delete), 0, 0); if ((p1 & 0x1) == 0) { return; } Mem_Free(p0); return; }
