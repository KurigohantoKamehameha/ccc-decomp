extern "C" void* D_08A2B648;
extern "C" void LoadWait_HideScreen(void*);
extern "C" void LoadWait_Close(void){ if (D_08A2B648) LoadWait_HideScreen(D_08A2B648); }
