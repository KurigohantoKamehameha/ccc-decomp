/* 0x088970FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089B89B8[];
extern "C" int func_089A29B0(int, void*);
extern "C" int func_088B6B04(int);
extern "C" void func_088970FC(int p0){ int r0 = func_089A29B0((p0 + 176), (&D_089B89B8)); if (r0 == 0) { return; } func_088B6B04((p0 + 80)); return; }
