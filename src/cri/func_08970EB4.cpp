/* 0x08970EB4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-strict-aliasing. */
struct S1;
struct S2;
struct S3;
struct S1 { char pad0[0x1C]; int f1C; };
struct S2 { char pad0[0x1F0]; S3* f1F0; };
struct S3 { int f0; char pad4[0x30]; int f34; };
extern "C" char D_08A21D9C[1];
extern "C" S1* func_08974404();
extern "C" int func_08984A78(int, void*, int);
extern "C" S2* func_08970E3C(S1*);
extern "C" int func_08970EB4(int p0, int p1){ S1* r0 = func_08974404(); if (r0 == 0) { func_08984A78(0, (&D_08A21D9C), -2); return -2; } S2* r2 = func_08970E3C(r0); if (r2 == 0) { return 0; } if (r0->f1C == 2) { return 0; } r2->f1F0->f0 = 5; r2->f1F0->f34 = p1; return 0; }
