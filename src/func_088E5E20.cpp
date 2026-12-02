struct B { int a, b, f8; }; struct A { int a; B* b; }; struct M { int a, b, c; A* fC; char pad[0x30 - 0x10]; int f30; };
extern "C" int func_088E5E20(M* m){ if (m->fC) return m->fC->b->f8 + m->f30; return 0; }
