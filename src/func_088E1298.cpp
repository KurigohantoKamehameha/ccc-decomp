/* 0x088E1298 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Starts a state machine: optional init of the sub-object with id 0x1340059, state 1, then func_0896C314(1), func_088BBB48(7). */
struct Obj { char pad[0x48]; int state; int pad2; char sub[1]; };
extern "C" void func_088B952C(void*, int);
extern "C" void func_0896C314(int);
extern "C" void func_088BBB48(int);
extern "C" void func_088E1298(Obj* o, int skip){ if (!skip) func_088B952C(o->sub, 0x1340059); o->state = 1; func_0896C314(1); func_088BBB48(7); }
