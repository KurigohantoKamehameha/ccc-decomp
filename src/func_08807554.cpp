/* 0x08807554 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char func_088074F0[];
extern "C" int func_08957470();
extern "C" int func_089574B0(int, void*);
extern "C" int func_08807554(void){ int r0 = func_08957470(); int r1 = func_089574B0(r0, (&func_088074F0)); return r1; }
