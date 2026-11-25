/* 0x088C4880 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089BC044[];
extern "C" char D_089BC030[];
extern "C" int func_0890DC54(void*, int, int, int, int);
extern "C" void func_088C4880(int p0){ if (!((p0 < 2) == 0)) { if (!(p0 < 0)) { func_0890DC54((&D_089BC030), 0, -1, 0, 0); return; } return; } if (!((p0 < 4) == 0)) { func_0890DC54((&D_089BC044), 0, -1, 0, 0); return; } return; }
