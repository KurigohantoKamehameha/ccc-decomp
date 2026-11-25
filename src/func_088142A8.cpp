/* 0x088142A8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" int strcpy(void*, int);
extern "C" void func_088142A8(S1* p0, int p1){ strcpy(((char*)p0 + 40), p1); if (!(p0->f4 == 0)) { strcpy(((char*)p0->f4 + 2448), (int)((char*)p0 + 40)); } return; }
