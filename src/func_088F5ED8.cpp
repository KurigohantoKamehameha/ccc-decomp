/* 0x088F5ED8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * delete[] if non-null. */
extern "C" void func_088E1B68(void*);
extern "C" void func_088F5ED8(void* p){ if (p) func_088E1B68(p); }
