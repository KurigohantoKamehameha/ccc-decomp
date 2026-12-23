extern "C" void* D_08B65510;
extern "C" int Osioki_GetModeDone(void*);
extern "C" int Osioki_IsModeDone(void){ if (D_08B65510) return Osioki_GetModeDone(D_08B65510); return 0; }
