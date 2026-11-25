/* 0x088C0FF0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A29408;
extern "C" int D_08A29AA0;
extern "C" int func_088C1984(int);
extern "C" int func_08912B70(int, int, int);
extern "C" void func_088C0FF0(void){ if (D_08A29408 == 0) { return; } func_088C1984(D_08A29408); func_08912B70(D_08A29AA0, 0x1, 0); return; }
