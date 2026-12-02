struct S1;
struct S1 { char pad0[0x5C]; int f5C; };
extern "C" S1* func_08967710();
extern "C" void func_089686AC(int p0){ S1* r0 = func_08967710(); if (r0 != 0) { r0->f5C = p0; return; } return; }
