/* 0x0888C95C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08B65000[];
extern "C" char D_08A28BD8[];
extern "C" int func_08889FBC(void*);
extern "C" int func_08987F38(void*);
extern "C" int func_0888C95C(void){ func_08889FBC((&D_08B65000)); int r1 = func_08987F38((&D_08A28BD8)); return r1; }
