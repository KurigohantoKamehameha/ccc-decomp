extern "C" char D_08A2DC70[];
extern "C" char D_089B9A8C[];
extern "C" char D_089B9A70[];
extern "C" char D_089B9A80[];
extern "C" char D_089B9A9C[];
extern "C" int func_0889F4E0();
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, void*, int, void*);
extern "C" void* func_0889F068(void){ int r0 = func_0889F4E0(); if (r0 == 0) { return 0; } memset((&D_08A2DC70), 0, 0x80); sprintf((&D_08A2DC70), (&D_089B9A8C), (&D_089B9A70), (&D_089B9A80), r0, (&D_089B9A9C)); return (&D_08A2DC70); }
