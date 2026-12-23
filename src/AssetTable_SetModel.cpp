struct S1;
struct S1 { int f0[1]; };
extern "C" int D_08A2B5FC;
extern "C" S1* D_08A2B5F0;
extern "C" void AssetTable_SetModel(int p0, int p1){ if ((p1 < D_08A2B5FC) == 0) { return; } D_08A2B5F0->f0[p1] = p0; return; }
