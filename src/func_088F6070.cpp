/* 0x088F6070 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Unlinks an object from its list and deletes it. */
struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };
struct Ob { char pad[0x50]; Lst list; };
extern "C" void func_088E41D0(Lst*);
extern "C" void func_088E1B34(void*);
extern "C" void func_088F6070(Ob* o){ func_088E41D0(&o->list); func_088E1B34(o); }
