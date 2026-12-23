struct S1;
struct S1 { char pad0[0x6]; short f6; short f8; short fA; };
extern "C" void ParticleList_Init(S1* p0){ p0->f6 = -1; p0->f8 = -1; p0->fA = 0; }
