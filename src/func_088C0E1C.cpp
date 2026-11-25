/* 0x088C0E1C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S2;
struct S3;
struct S4;
struct S1 { char pad0[0x48]; S2* f48; char pad4C[0x110]; int f15C; };
struct S2 { char pad0[0x4]; S3* f4; };
struct S3 { char pad0[0x88]; S4* f88; };
struct S4 { char pad0[0x14A0]; int f14A0; };
extern "C" S1* D_08A29408;
extern "C" void func_088C0E1C(void){ if (D_08A29408 == 0) { return; } D_08A29408->f15C = (D_08A29408->f15C | 0x2); if ((D_08A29408->f15C & 0x8) != 0) { return; } D_08A29408->f48->f4->f88->f14A0 = (D_08A29408->f48->f4->f88->f14A0 | 0x4); return; }
