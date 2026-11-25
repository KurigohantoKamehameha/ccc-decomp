/* 0x088E5E48 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Null-safe read of the first word. */
extern "C" int func_088E5E48(int* p){ if (p) return *p; return 0; }
