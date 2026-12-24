struct S1 { char pad0[0x8]; int f8[1]; };
extern "C" S1 g_InfoMatrixFiles;
extern "C" int InfoMatrix_GetRules(int p0)
{
    if (p0 < 0) {
        return 0;
    }
    if ((p0 < 8) == 0) {
        return 0;
    }
    return g_InfoMatrixFiles.f8[p0];
}
