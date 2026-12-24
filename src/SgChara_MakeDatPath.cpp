extern "C" char g_SgCharaDatPath[];
extern "C" char s_fmt_s_s_s_s[];
extern "C" char s_interface_sg_2[];
extern "C" char s_sg[];
extern "C" char s_dat[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* SgChara_MakeDatPath(void){ int r0 = Sg_GetCharaCode(); if (r0 == 0) { return 0; } memset((&g_SgCharaDatPath), 0, 0x80); sprintf((&g_SgCharaDatPath), (&s_fmt_s_s_s_s), (&s_interface_sg_2), (&s_sg), r0, (&s_dat)); return (&g_SgCharaDatPath); }
