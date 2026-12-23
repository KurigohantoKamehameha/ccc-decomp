extern "C" void* D_08A28F20;
extern "C" int SgPack_StartLoad(void*);
extern "C" int SgPack_Request(void){ if (D_08A28F20) return SgPack_StartLoad(D_08A28F20); return 0; }
