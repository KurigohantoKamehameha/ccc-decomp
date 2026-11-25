/* 0x08808754 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char func_089090FC[];
extern "C" int func_08988594(int, int, int, void*);
extern "C" int func_08808754(int p0){ func_08988594(p0, 0x3, 0x40, (&func_089090FC)); return p0; }
