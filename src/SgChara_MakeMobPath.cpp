extern "C" char g_SgCharaMobPath[];
extern "C" char D_089B9A8C[];
extern "C" char D_089B9A70[];
extern "C" char D_089B9A80[];
extern "C" char D_089B9A9C[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* SgChara_MakeMobPath(void){ int r0 = Sg_GetCharaCode(); if (r0 == 0) { return 0; } memset((&g_SgCharaMobPath), 0, 0x80); sprintf((&g_SgCharaMobPath), (&D_089B9A8C), (&D_089B9A70), (&D_089B9A80), r0, (&D_089B9A9C)); return (&g_SgCharaMobPath); }
