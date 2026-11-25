/* 0x088E10FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Deleting destructor of a class with its vtable at +0x44 (base destructor func_0890F004). */
struct Obj { char pad[0x34]; unsigned char f34; char pad2[0x44 - 0x35]; void* vtbl; char pad3[0x50 - 0x48]; char sub[1]; };
extern "C" char D_08A2CFF0[];
extern "C" void func_088B94F8(void*, int);
extern "C" void func_0890F004(Obj*, int);
extern "C" void func_088E1B34(void*);
extern "C" void func_088E10FC(Obj* o, int flag){ if (o) { o->vtbl = D_08A2CFF0; o->f34 = 1; func_088B94F8(o->sub, 2); func_0890F004(o, 0); if (flag & 1) func_088E1B34(o); } }
