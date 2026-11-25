/* 0x0893B118 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; char pad35[0x1B]; int f50; };
extern "C" int func_0893AAD4(void*, int);
extern "C" int func_0890E5E8(void*);
extern "C" void func_0893B118(S1* p0){ if (!((p0->f50 & 0x8) != 0)) { func_0893AAD4(((char*)p0 + 80), 0x1); if (!((p0->f50 & 0x1) == 0)) { func_0890E5E8(((char*)p0 + 304)); p0->f34 = 0x1; } } return; }
