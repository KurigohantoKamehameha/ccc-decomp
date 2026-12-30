struct S1;
struct S1 { int f0; char pad4[0x4]; int f8; };
extern "C" int func_0898707C(S1* p0, int size, const char* name, int align, int arg){ return ((int (*)(int, int, const char*, int, int))(p0->f0))(p0->f8, size, name, align, arg); }
