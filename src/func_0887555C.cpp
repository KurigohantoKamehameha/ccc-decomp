/* 0x0887555C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int D_08A28840;
extern "C" char D_089B502C[];
extern "C" int func_0890DC54(void*, int, int, int, int);
extern "C" void func_0887555C(void){ if (D_08A28840 != 0) { return; } D_08A28840 = (D_08A28840 + 1); func_0890DC54((&D_089B502C), 0, -1, 0, 0); return; }
