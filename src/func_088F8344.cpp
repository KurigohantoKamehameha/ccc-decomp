/* 0x088F8344 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deletes an object and its array at +8. */
struct O { int a, b; void* f8; };
extern "C" void func_088E1B68(void*);
extern "C" void func_088E1B34(void*);
extern "C" void func_088F8344(O* o){ if (o) { if (o->f8) func_088E1B68(o->f8); func_088E1B34(o); } }
