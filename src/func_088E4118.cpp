/* 0x088E4118 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Takes the first free node of a pool and returns its data pointer (null when empty). */
struct Node { void* data; };
struct P { int n; int sz; int s8; Node* first; };
extern "C" void func_088E41D0(Node*);
extern "C" void* func_088E4118(P* p){ if (p != 0 && p->first != (Node*)&p->s8) { Node* n = p->first; void* d = n->data; func_088E41D0(n); return d; } return 0; }
