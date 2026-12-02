struct S1;
struct S1 { char pad0[0x88]; int f88; };
extern "C" int func_088B9DE4(S1*);
extern "C" int func_088B9EDC(S1* p0, int p1){ int r0 = func_088B9DE4(p0); if (r0 <= 0) { return 0; } if ((p1 < r0) == 0) { return 0; } if (p0 == 0) { return 0; } return (p0->f88 + ((p1 << 9) - (p1 << 5))); }
