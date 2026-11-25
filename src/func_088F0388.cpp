/* 0x088F0388 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Bounds-checked store into a 1024-entry table. */
extern "C" int D_08B69BC0[];
extern "C" void func_088F0388(int i, int v){ if (i != -1 && i >= 0 && i < 0x400) D_08B69BC0[i] = v; }
