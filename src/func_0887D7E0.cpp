struct S1;
struct S1 { char pad0[0x1224]; int f1224; char pad1228[0x5028]; int f6250; };
extern "C" int func_0887C168(int);
extern "C" int func_0887D7E0(S1* p0){ int r0 = func_0887C168(p0->f1224); p0->f6250 = r0; return r0; }
