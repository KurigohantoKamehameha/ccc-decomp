/* 0x088D6014 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char func_089A4DF0[];
extern "C" int func_08988760(int, int, int, void*, int, int);
extern "C" int func_088E1B34(int);
extern "C" void func_088D6014(int p0, int p1){ if (p0 == 0) { return; } func_08988760((p0 + 8512), 0xA, 0x70, (&func_089A4DF0), 0, 0); if ((p1 & 0x1) == 0) { return; } func_088E1B34(p0); return; }
