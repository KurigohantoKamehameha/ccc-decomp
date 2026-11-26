/* 0x08972F38 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x18]; int f18; char pad1C[0x20]; int f3C; };
extern "C" char D_08A22024[1];
extern "C" int func_089848EC(int, void*);
extern "C" void* func_08972F38(S1* p0){ if (p0->f18 != 4) { func_089848EC(0, (&D_08A22024)); return 0; } return (void*)((char*)p0->f3C + 32); }
