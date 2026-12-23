extern "C" int D_08A29440;
extern "C" int Mem_New(int);
extern "C" int TriggerGet_Ctor(int);
extern "C" void TriggerGet_Open(void){ if (D_08A29440 != 0) { return; } int r0 = Mem_New(0x54); if (r0 == 0) { return; } TriggerGet_Ctor(r0); return; }
