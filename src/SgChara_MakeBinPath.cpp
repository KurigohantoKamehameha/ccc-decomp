extern "C" char g_SgCharaBinPath[];
extern "C" char D_089B9A64[];
extern "C" char D_089B9A70[];
extern "C" char D_089B9A80[];
extern "C" char D_089B9AAC[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* SgChara_MakeBinPath(void){ int r0 = Sg_GetCharaCode(); if (r0 == 0) { return 0; } memset((&g_SgCharaBinPath), 0, 0x80); sprintf((&g_SgCharaBinPath), (&D_089B9A64), (&D_089B9A70), (&D_089B9A80), r0, (&D_089B9AAC)); return (&g_SgCharaBinPath); }
