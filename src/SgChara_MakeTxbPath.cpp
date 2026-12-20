extern "C" char D_08A2DCF0[];
extern "C" char D_089B9A64[];
extern "C" char D_089B9A70[];
extern "C" char D_089B9A80[];
extern "C" char D_089B9AA4[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* SgChara_MakeTxbPath(void){ int r0 = Sg_GetCharaCode(); if (r0 == 0) { return 0; } memset((&D_08A2DCF0), 0, 0x80); sprintf((&D_08A2DCF0), (&D_089B9A64), (&D_089B9A70), (&D_089B9A80), r0, (&D_089B9AA4)); return (&D_08A2DCF0); }
