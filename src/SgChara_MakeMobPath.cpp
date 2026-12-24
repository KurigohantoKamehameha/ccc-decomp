extern "C" char g_SgCharaMobPath[];
extern "C" char s_s_smot_s_s[];
extern "C" char s_interface_sg_2[];
extern "C" char s_sg[];
extern "C" char s_mob[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* SgChara_MakeMobPath(void){ int r0 = Sg_GetCharaCode(); if (r0 == 0) { return 0; } memset((&g_SgCharaMobPath), 0, 0x80); sprintf((&g_SgCharaMobPath), (&s_s_smot_s_s), (&s_interface_sg_2), (&s_sg), r0, (&s_mob)); return (&g_SgCharaMobPath); }
