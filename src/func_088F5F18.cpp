/* 0x088F5F18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Destroys every object in the list at +0x50 (func_088F6070 on each). */
struct Node { void* data; Node* next; };
struct Lst { int a; Node* first; };
struct Ob { char pad[0x50]; Lst list; };
extern "C" void func_088F6070(void*);
extern "C" void func_088F5F18(Ob* o){ Node* n = o->list.first; while (n != (Node*)&o->list) { void* d = n->data; n = n->next; func_088F6070(d); } }
