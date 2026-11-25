/* 0x088F030C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Creates the 0x48-byte manager singleton (base ctor, vtable D_08A2D4B0, registered with D_08A29A48) into D_08A29830. */
struct C { char pad[0x44]; void* vt; };
extern "C" void* func_088E1994(unsigned int);
extern "C" void func_0890EF1C(C*, int);
extern "C" void func_0890F250(void*, C*);
extern "C" void func_0890F160(C*, int);
extern "C" char D_08A2D4B0[];
extern "C" void* D_08A29A48;
extern "C" C* D_08A29830;
extern "C" void func_088F030C(void){ C* r = 0; C* p = (C*)func_088E1994(0x48); if (p) { func_0890EF1C(p, 0); p->vt = D_08A2D4B0; func_0890F250(D_08A29A48, p); func_0890F160(p, 4); r = p; } D_08A29830 = r; }
