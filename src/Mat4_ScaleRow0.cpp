struct S1;
struct S2;
struct S1 { float m00; float m01; float m02; float m03; };
struct S2 { float m00; float m01; float m02; float m03; };
extern "C" S2* Mat4_ScaleRow0(S2* p0, S1* p1, float x0){ p0->m00 = (p1->m00 * x0); p0->m01 = (p1->m01 * x0); p0->m02 = (p1->m02 * x0); p0->m03 = (p1->m03 * x0); return p0; }
