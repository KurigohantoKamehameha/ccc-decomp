struct S1;
struct S1 { char pad0[0x274]; int f274; };
extern "C" void* func_089774F0(S1* p0){ if (p0 == 0) { return 0; } return (void*)((p0->f274 == 0) ? 0 : p0); }
