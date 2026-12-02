extern "C" int D_08A287A8;
extern "C" char D_089B4DAC[];
extern "C" char D_089B4DC8[];
extern "C" char D_089B4DE4[];
extern "C" char D_08A287A0[];
extern "C" char D_08A287A4[];
extern "C" int LayoutRes_Load(void*, int, int);
extern "C" int func_088B988C(int);
extern "C" int func_088E5674(void*, int);
extern "C" int func_088054F8(void*, void*, void*);
extern "C" int func_08873B6C(void){ int r0 = LayoutRes_Load((&D_089B4DAC), 0x41E, D_08A287A8); if (r0 == 0) { return 0; } int r1 = func_088B988C(0x41E); if (r1 == 0) { return 0; } int r2 = func_088E5674((&D_089B4DC8), 0x41E); if (r2 == 0) { return 0; } func_088054F8((&D_089B4DE4), (&D_08A287A0), (&D_08A287A4)); return 0x1; }
