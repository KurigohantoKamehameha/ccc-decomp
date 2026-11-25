/* 0x088F2970 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Destroys a loaded-resource wrapper: frees its array, its resource and itself. */
struct In { void* r; };
struct O { In* f0; void* f4; };
extern "C" void func_088E1B68(void*);
extern "C" void func_0890C958(void*);
extern "C" void func_088E1B34(void*);
extern "C" void func_088F2970(O* o){ if (o) { if (o->f4) func_088E1B68(o->f4); if (o->f0) { func_0890C958(o->f0->r); func_088E1B34(o->f0); } func_088E1B34(o); } }
