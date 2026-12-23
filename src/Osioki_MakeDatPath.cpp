struct S1;
struct S1 { char pad0[0x324]; int f324; };
extern "C" char D_08A2DAF0[];
extern "C" char D_089B8B34[];
extern "C" char D_089B8B40[];
extern "C" int Osioki_GetCharaCode(S1*, int);
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, int);
extern "C" void* Osioki_MakeDatPath(S1* p0){ int r0 = Osioki_GetCharaCode(p0, p0->f324); if (r0 == 0) { return 0; } memset((&D_08A2DAF0), 0, 0x40); sprintf((&D_08A2DAF0), (&D_089B8B34), (&D_089B8B40), r0); return (&D_08A2DAF0); }
