/* 0x08957C08 — matches SNC 1.2.7503.0 -O2 CPP. */
struct E { short d; short i; void (*f)(void *, int); };
struct B { char pad[0x44]; struct E *vt; };
extern "C" struct B *D_08A2B530;
extern "C" void func_08957C08(void){ struct B *b = D_08A2B530; if (b) { struct E *e = &b->vt[1]; e->f((char *)b + e->d, 3); D_08A2B530 = 0; } }

