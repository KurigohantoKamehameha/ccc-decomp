extern "C" int D_08A28C10;
extern "C" int Mem_New(int);
extern "C" int ModeSelect_Ctor(int);
extern "C" void ModeSelect_Open(void){ if (D_08A28C10 != 0) { return; } int r0 = Mem_New(0x200); if (r0 == 0) { return; } ModeSelect_Ctor(r0); return; }
