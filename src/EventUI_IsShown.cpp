extern "C" void* D_08B64F90;
extern "C" int EventUI_GetShown(void*);
extern "C" int EventUI_IsShown(void){ if (D_08B64F90) return EventUI_GetShown(D_08B64F90); return 0; }
