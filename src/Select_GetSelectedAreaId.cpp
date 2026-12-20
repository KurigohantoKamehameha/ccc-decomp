struct S1;
struct S1 { char pad0[0xB4]; int fB4; };
extern "C" int Select_GetAreaId(S1*, int);
extern "C" int Select_GetSelectedAreaId(S1* p0){ int r0 = Select_GetAreaId(p0, p0->fB4); return r0; }
