struct S1;
struct S1 { char pad0[0x44C]; float f44C; float f450; };
extern "C" int g_Camera;
extern "C" int func_0882E1F0(int, float);
extern "C" int func_0882E20C(int, float);
extern "C" int func_0884E704(S1* p0){ func_0882E1F0(g_Camera, p0->f44C); int r1 = func_0882E20C(g_Camera, p0->f450); return r1; }
