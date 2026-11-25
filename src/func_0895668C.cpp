/* 0x0895668C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08AF0CE0;
extern "C" int func_08953D5C(int, int);
extern "C" void func_0895668C(int p0){ if ((D_08AF0CE0 & 0x1) == 0) { return; } if (p0 == 0) { return; } func_08953D5C(p0, (D_08AF0CE0 & 0x1)); return; }
