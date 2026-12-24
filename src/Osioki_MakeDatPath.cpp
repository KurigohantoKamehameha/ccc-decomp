struct S1;
struct S1 { char pad0[0x324]; int f324; };
extern "C" char g_OsiokiDatPath[];
extern "C" char s_sos_s_dat[];
extern "C" char s_interface_osioki[];
extern "C" int Osioki_GetCharaCode(S1*, int);
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, int);
extern "C" void* Osioki_MakeDatPath(S1* p0){ int r0 = Osioki_GetCharaCode(p0, p0->f324); if (r0 == 0) { return 0; } memset((&g_OsiokiDatPath), 0, 0x40); sprintf((&g_OsiokiDatPath), (&s_sos_s_dat), (&s_interface_osioki), r0); return (&g_OsiokiDatPath); }
