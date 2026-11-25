/* 0x08912F08 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Stops everything and clears the current BGM. */
extern "C" void func_08912538(void*);
extern "C" void func_08912E54(void*, int);
extern "C" void func_08912F08(void* o){ func_08912538(o); func_08912E54(o, 0); }
