struct S1;
struct S1 { char pad0[0xD0]; int layer; };
extern "C" int g_NamePlateLayer;
extern "C" S1* LayoutRes_Get(int, int);
extern "C" int NamePlate_GetLayer(void){ if (g_NamePlateLayer >= 0) { return g_NamePlateLayer; } S1* r0 = LayoutRes_Get(0x20, 0x1); return r0->layer; }
