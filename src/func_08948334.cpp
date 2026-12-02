struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int memcpy_fast(int, int, int);
extern "C" int func_08948334(S1* p0, int p1){ int r0 = memcpy_fast((p0->f4 + 576), p1, 0x40); return r0; }
