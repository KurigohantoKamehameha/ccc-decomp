/* 0x0895A920 — matches SNC 1.2.7503.0 -O2 CPP. */
struct O { char pad[0xf0]; int key; };
struct Slot { int id; O *o; float f; int x; Slot() : id(-1), o(0), f(-1.0f), x(-1) {} };
extern "C" Slot D_08B6CB00[1]; extern "C" void func_08954C00(O *);
extern "C" void func_0895A920(int key){ int i; Slot *e; for (i = 0, e = D_08B6CB00; i < 36; i++, e++) { if (e->o && e->o->key == key) { func_08954C00(e->o); *e = Slot(); } } }

