/* 0x08873DCC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int func_0888CD84(int, int);
extern "C" int func_088B6764(int, int);
extern "C" int func_0880559C(int, int);
extern "C" int func_088E1B34(int);
extern "C" void func_08873DCC(int p0, int p1){ if (p0 == 0) { return; } func_0888CD84((p0 + 112), 0x2); func_088B6764((p0 + 16), 0x2); func_0880559C(p0, 0x2); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }
