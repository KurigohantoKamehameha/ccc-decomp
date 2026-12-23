struct S1;
struct S1 { char pad0[0x230]; float f230; };
extern "C" void LookAt_SetRange(S1* p0, float x0){ p0->f230 = (x0 * x0); }
