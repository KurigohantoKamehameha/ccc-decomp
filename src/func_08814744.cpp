/* 0x08814744 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char func_08813AC8[];
extern "C" int D_08B64450;
extern "C" int func_08988594(int, int, int, void*);
extern "C" int func_08814744(void){ int r0 = func_08988594(0, 0x32, 0xC0, (&func_08813AC8)); D_08B64450 = r0; return r0; }
