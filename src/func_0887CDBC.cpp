/* 0x0887CDBC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B6964[];
extern "C" char D_089B64C0[];
extern "C" int func_0890D4E0(void*);
extern "C" int func_089A0FAC(int, void*, int);
extern "C" int func_0887CDBC(int p0){ func_0890D4E0((&D_089B6964)); int r1 = func_089A0FAC((p0 + 4624), (&D_089B64C0), 0); return r1; }
