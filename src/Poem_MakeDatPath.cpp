struct S1;
struct S1 { char pad0[0x144]; int f144; };
extern "C" char D_08A2E4B0[];
extern "C" char D_089BD55C[];
extern "C" char D_089BD56C[];
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*, int);
extern "C" void* Poem_MakeDatPath(S1* p0){ if (p0->f144 < 0) { return 0; } if ((p0->f144 < 9) == 0) { return 0; } memset((&D_08A2E4B0), 0, 0x80); sprintf((&D_08A2E4B0), (&D_089BD55C), (&D_089BD56C), p0->f144); return (&D_08A2E4B0); }
