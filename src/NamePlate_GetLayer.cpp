struct S1;
struct S1 { char pad0[0xD0]; int fD0; };
extern "C" int D_08A2A378;
extern "C" S1* LayoutRes_Get(int, int);
extern "C" int NamePlate_GetLayer(void){ if (D_08A2A378 >= 0) { return D_08A2A378; } S1* r0 = LayoutRes_Get(0x20, 0x1); return r0->fD0; }
