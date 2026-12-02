struct S1;
struct S1 { char pad0[0x32C]; int f32C; };
extern "C" S1* func_0884C7F8();
extern "C" int func_0884C644(int p0){ S1* r0 = func_0884C7F8(); if (r0 == 0) { return 0; } return ((r0->f32C & p0) != 0); }
