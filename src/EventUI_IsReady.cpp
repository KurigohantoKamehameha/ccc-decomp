extern "C" void* D_08B64F90;
extern "C" int EventUI_GetReady(void*);
extern "C" int EventUI_IsReady(void){ if (D_08B64F90) return EventUI_GetReady(D_08B64F90); return 0; }
