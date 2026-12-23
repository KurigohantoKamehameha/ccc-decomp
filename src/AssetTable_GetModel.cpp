struct S1;
struct S1 { int f0[1]; };
extern "C" int g_AssetModelCount;
extern "C" S1* g_AssetModels;
extern "C" int AssetTable_GetModel(int p0){ int ret; if ((p0 < g_AssetModelCount) == 0) { ret = 0x0; } else { ret = g_AssetModels->f0[p0]; } return ret; }
