struct S1;
struct S1 { char pad0[0x324]; int f324; };
extern "C" char g_SgTxbPath[];
extern "C" char D_089B8B7C[];
extern "C" char D_089B8B60[];
extern "C" int Osioki_GetCharaCode(S1*, int);
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, int);
extern "C" void* Sg_MakeTxbPath(S1* p0){ int r0 = Osioki_GetCharaCode(p0, p0->f324); if (r0 == 0) { return 0; } memset((&g_SgTxbPath), 0, 0x40); sprintf((&g_SgTxbPath), (&D_089B8B7C), (&D_089B8B60), r0); return (&g_SgTxbPath); }
