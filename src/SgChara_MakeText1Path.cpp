extern "C" char g_SgCharaText1Path[];
extern "C" char s_s_s_s_text1_s[];
extern "C" char s_interface_sg_2[];
extern "C" char s_sg[];
extern "C" char s_bin_2[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* SgChara_MakeText1Path(void){ int r0 = Sg_GetCharaCode(); if (r0 == 0) { return 0; } memset((&g_SgCharaText1Path), 0, 0x80); sprintf((&g_SgCharaText1Path), (&s_s_s_s_text1_s), (&s_interface_sg_2), (&s_sg), r0, (&s_bin_2)); return (&g_SgCharaText1Path); }
