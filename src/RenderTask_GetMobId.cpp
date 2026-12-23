struct S1;
struct S2;
struct S1 { char pad0[0x1C]; S2* f1C; };
struct S2 { int f0; };
extern "C" int RenderTask_GetMobId(S1* p0){  return p0->f1C->f0; }
