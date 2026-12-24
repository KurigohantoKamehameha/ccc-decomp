struct S1;
struct S2;
struct S1 { char pad0[0x10]; float m10; float m11; float m12; float m13; };
struct S2 { char pad0[0x10]; float m10; float m11; float m12; float m13; };
extern "C" S2* Mat4_ScaleRow1(S2* p0, S1* p1, float x0){ p0->m10 = (p1->m10 * x0); p0->m11 = (p1->m11 * x0); p0->m12 = (p1->m12 * x0); p0->m13 = (p1->m13 * x0); return p0; }
