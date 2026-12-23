extern "C" void* D_08A2B650;
extern "C" int DemoScene_IsWaitDone(void*);
extern "C" int DemoScene_UpdateOpen(void){ if (D_08A2B650) return DemoScene_IsWaitDone(D_08A2B650); return 0; }
