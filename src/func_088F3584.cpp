struct O { char pad[0x160]; char m160[0x80]; char m1E0[4]; };
extern "C" void func_088F3620(O*, void*);
extern "C" void func_088F5740(void*, void*, void*, int, float);
extern "C" void func_088F3584(O* o, void* a, float t){ void* b = a; func_088F3620(o, b); func_088F5740(b, o->m1E0, o->m160, 1, t); }
