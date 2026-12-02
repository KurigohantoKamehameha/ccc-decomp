struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" char D_08A2D050[];
extern "C" void func_0890ACB8(C*);
extern "C" void func_0890E674(C*, int);
extern "C" void* func_088E1918(int);
extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_0890AC48(C* c, int flag){ if (c) { c->vt = D_08A2D050; func_0890ACB8(c); func_0890E674(c, 0); if (flag & 1) func_0890E7CC(func_088E1918(3), c); } }
