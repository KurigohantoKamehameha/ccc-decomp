struct S1;
struct S1 { char pad0[0x1A4]; int f1A4; int f1A8; char pad1AC[0x90]; short f23C; short f23E; short f240; short f242; };
extern "C" int sceVfpuMemset(S1*, int, int);
extern "C" int Vfpu_Mat4Identity(S1*);
extern "C" int Particle_Clear(S1* p0){ sceVfpuMemset(p0, 0, 0x250); Vfpu_Mat4Identity(p0); int r2 = Vfpu_Mat4Identity((S1*)((char*)p0 + 64)); p0->f1A4 = 0; p0->f1A8 = 0; p0->f23C = 0; p0->f23E = -1; p0->f240 = -1; p0->f242 = -1; return r2; }
