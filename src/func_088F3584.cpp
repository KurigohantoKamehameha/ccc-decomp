/* 0x088F3584 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Updates a model instance then poses it (func_088F5740 with the matrices at +0x1E0/+0x160). */
struct O { char pad[0x160]; char m160[0x80]; char m1E0[4]; };
extern "C" void func_088F3620(O*, void*);
extern "C" void func_088F5740(void*, void*, void*, int, float);
extern "C" void func_088F3584(O* o, void* a, float t){ void* b = a; func_088F3620(o, b); func_088F5740(b, o->m1E0, o->m160, 1, t); }
