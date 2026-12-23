extern "C" void* D_08B64F90;
extern "C" void EventUI_StartClose(void*);
extern "C" void EventUI_Close(void){ if (D_08B64F90) EventUI_StartClose(D_08B64F90); }
