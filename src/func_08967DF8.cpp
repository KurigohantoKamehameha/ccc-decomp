/* 0x08967DF8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x70]; int f70; char pad74[0x14]; int f88; };
extern "C" int func_0893A894(void*, int);
extern "C" int func_0893AC58(void*, int);
extern "C" void func_08967DF8(S1* p0){ if (!(p0->f70 == -1)) { func_0893A894(((char*)p0 + 128), p0->f70); func_0893AC58(((char*)p0 + 128), p0->f88); } return; }
