extern "C" void* D_08A2B650;
extern "C" void DemoScene_Release(void*);
extern "C" void DemoScene_Close(void){ if (D_08A2B650) DemoScene_Release(D_08A2B650); }
