struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" int func_0893A9B0(void*);
extern "C" int func_0893B0C4(S1* p0){ int r0 = func_0893A9B0(((char*)p0 + 80)); p0->f34 = 0x1; return r0; }
