extern "C" char D_08A2DF70[];
extern "C" char D_089B9AE4[];
extern "C" char D_089B9A70[];
extern "C" char D_089B9A80[];
extern "C" char D_089B9AAC[];
extern "C" int Sg_GetCharaCode();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* SgChara_MakeText4Path(void){ int r0 = Sg_GetCharaCode(); if (r0 == 0) { return 0; } memset((&D_08A2DF70), 0, 0x80); sprintf((&D_08A2DF70), (&D_089B9AE4), (&D_089B9A70), (&D_089B9A80), r0, (&D_089B9AAC)); return (&D_08A2DF70); }
