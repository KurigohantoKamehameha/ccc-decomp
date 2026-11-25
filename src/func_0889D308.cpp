/* 0x0889D308 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char func_0889D2B4[];
extern "C" int func_08988594(int, int, int, void*);
extern "C" int func_0889D348(int);
extern "C" int func_0889D308(int p0){ func_08988594(p0, 0x16, 0x40, (&func_0889D2B4)); func_0889D348(p0); return p0; }
