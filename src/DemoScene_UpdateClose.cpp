extern "C" void* D_08A2B650;
extern "C" int DemoScene_IsReleased(void*);
extern "C" int DemoScene_UpdateClose(void){ if (D_08A2B650) return DemoScene_IsReleased(D_08A2B650); return 0; }
