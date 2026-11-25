/* 0x088DEA60 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089BDB54[];
extern "C" int strcmp(int, void*);
extern "C" int func_088DEA60(int p0){ if (p0 == 0) { return 0; } int r0 = strcmp((p0 + 288), (&D_089BDB54)); if (r0 != 0) { return 0; } return 0x1; }
