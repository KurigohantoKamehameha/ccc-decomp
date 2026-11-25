/* 0x0888C988 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char func_088B670C[];
extern "C" int func_08988594(int, int, int, void*);
extern "C" int func_0888C988(int p0){ func_08988594(p0, 0x3, 0x60, (&func_088B670C)); return p0; }
