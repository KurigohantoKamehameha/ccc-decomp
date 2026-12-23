extern "C" int D_08A29448;
extern "C" int Mem_New(int);
extern "C" int TriggerUse_Ctor(int);
extern "C" void TriggerUse_Open(void){ if (D_08A29448 != 0) { return; } int r0 = Mem_New(0x54); if (r0 == 0) { return; } TriggerUse_Ctor(r0); return; }
