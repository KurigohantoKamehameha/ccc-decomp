/* 0x08944FD4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S2;
struct S1;
struct S2 { char pad0[0x4]; signed char f4; char pad5[0x3]; short f8; short fA; };
struct S1 { char pad0[0x3]; signed char f3; char pad4[0x4]; short f8; short fA; };
extern "C" int func_089441E8(S2*);
extern "C" S1* func_089441FC(int, int, int);
extern "C" int func_08944210(S2*, int, int);
extern "C" void func_08944FD4(S2* p0, int p1){ func_089441E8(p0); if (!(p1 == 0)) { S1* r1 = func_089441FC(p1, 0xC, 0); p0->f8 = r1->f8; p0->fA = r1->fA; p0->f4 = ((p0->f4 & -5) | (((r1->f3 & 0xFF) & 0x1) << 2)); func_08944210(p0, p1, 0xC); } return; }
