/* 0x08912D28 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True if slot x is in use. */
extern "C" int func_08910440(int);
extern "C" int func_08912D28(void* o, int x){ if (func_08910440(x)) return 1; return 0; }
