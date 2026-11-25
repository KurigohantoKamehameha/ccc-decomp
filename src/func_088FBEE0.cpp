/* 0x088FBEE0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Dispatches on flag 0x20 to one of two update routines. */
struct T { unsigned int f0; };
extern "C" void func_08901354(T*);
extern "C" void func_088FBF20(T*);
extern "C" void func_088FBEE0(T* t){ if (t->f0 & 0x20) func_08901354(t); else func_088FBF20(t); }
