/* 0x088FAAE0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Releases the held resource. */
struct R { void* f0; };
extern "C" void func_0890C958(void*);
extern "C" void func_088FAAE0(R* r){ if (r->f0) { func_0890C958(r->f0); r->f0 = 0; } }
