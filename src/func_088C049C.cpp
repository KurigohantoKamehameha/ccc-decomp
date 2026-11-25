/* 0x088C049C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29400;
extern "C" int func_088C064C(int, int, int, int, int, int, int, int);
extern "C" void func_088C049C(int p0, int p1, int p2, int p3, int p4){ if (D_08A29400 == 0) { return; } func_088C064C(D_08A29400, p0, p1, p2, p3, p4, p2, p3); return; }
