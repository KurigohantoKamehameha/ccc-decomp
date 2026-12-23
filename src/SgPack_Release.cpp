extern "C" void* D_08A28F20;
extern "C" void SgPack_Free(void*);
extern "C" void SgPack_Release(void){ if (D_08A28F20) SgPack_Free(D_08A28F20); }
