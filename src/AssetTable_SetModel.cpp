struct S1;
struct S1 { int f0[1]; };
extern "C" int g_AssetModelCount;
extern "C" S1* g_AssetModels;
extern "C" void AssetTable_SetModel(int p0, int p1){ if ((p1 < g_AssetModelCount) == 0) { return; } g_AssetModels->f0[p1] = p0; return; }
