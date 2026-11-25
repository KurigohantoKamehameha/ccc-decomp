/* 0x088F5EFC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Initialises the intrusive list at +0x50. */
struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };
struct Ob { char pad[0x50]; Lst list; };
extern "C" void func_088E418C(Lst*);
extern "C" void func_088F5EFC(Ob* o){ func_088E418C(&o->list); }
