extern "C" int Mem_New(int);
extern "C" int Tutorial_Ctor(int, int);
extern "C" void Tutorial_Open(int p0){ int r0 = Mem_New(0x6C); if (r0 == 0) { return; } Tutorial_Ctor(r0, p0); return; }
