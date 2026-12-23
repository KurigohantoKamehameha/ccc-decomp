extern "C" void* D_08A28F20;
extern "C" int SgPack_IsReady(void*);
extern "C" int SgPack_IsLoaded(void){ if (D_08A28F20) return SgPack_IsReady(D_08A28F20); return 0; }
