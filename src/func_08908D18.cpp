/* 0x08908D18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Bytes per unit for a block type: 0x10 for types 0-1, 0x100 for types 2-3, else 0. */
extern "C" int func_08908D18(int t){ switch (t) { case 0: return 0x10; case 1: return 0x10; case 2: return 0x100; case 3: return 0x100; } return 0; }
