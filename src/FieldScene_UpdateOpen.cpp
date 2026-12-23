extern "C" void* D_08A2B620;
extern "C" int FieldScene_IsOpen(void*);
extern "C" int FieldScene_UpdateOpen(void){ if (D_08A2B620) return FieldScene_IsOpen(D_08A2B620); return 0; }
