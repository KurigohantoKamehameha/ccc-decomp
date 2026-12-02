struct S1;
struct S1 { char pad0[0x80]; unsigned char f80; };
extern "C" int func_0889C924(S1*);
extern "C" void* func_0889C9AC(S1* p0){ func_0889C924(p0); func_0889C924((S1*)((char*)p0 + 64)); p0->f80 = 0; return p0; }
