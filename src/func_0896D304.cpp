/* 0x0896D304 — matches SNC 1.2.7503.0 -O2 CPP. */
struct V3 { float x, y, z; };
struct O { char pad[0x120]; V3 v; };
extern "C" O *func_0895B31C(void);
extern "C" void func_0896D304(float f){ O *o = func_0895B31C(); if (o) { V3 t; t.x = f; t.y = f; t.z = f; o->v = t; } }

