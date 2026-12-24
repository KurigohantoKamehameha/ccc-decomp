struct S1;
struct S2;
struct S1 { char pad0[0x20]; float m20; float m21; float m22; float m23; };
struct S2 { char pad0[0x20]; float m20; float m21; float m22; float m23; };
extern "C" S2* Mat4_ScaleRow2(S2* p0, S1* p1, float x0){ p0->m20 = (p1->m20 * x0); p0->m21 = (p1->m21 * x0); p0->m22 = (p1->m22 * x0); p0->m23 = (p1->m23 * x0); return p0; }
