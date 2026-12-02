/* 0x0882E180 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); virtual void f1(); };
struct C : B { unsigned f48; };
extern "C" int func_0882E180(C *c){ if (c->f48 & 0x20) { c->f1(); c->f48 &= ~0x20; return 1; } return 0; }
