struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_InfoMatrix;
extern "C" void InfoMatrix_Close(void){ if (g_InfoMatrix) { g_InfoMatrix->v = 1; g_InfoMatrix = 0; } }
