/* 0x088687A4 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" void *func_088E1994(unsigned);
inline void *operator new(unsigned n){ return func_088E1994(n); }
inline void *operator new(unsigned, void *p){ return p; }
struct NB { NB *next; NB *prev; };
template<class T> struct Node : NB { T v; };
struct It { NB *p; It(NB *q) : p(q) {} It(const It &o) : p(o.p) {} NB *node() const { return p; } };
template<class T> struct List { NB *head; It end(){ return It(head); } It insert(It pos, const T &x){ Node<T> *n = (Node<T> *)::operator new(sizeof(Node<T>)); new (&n->v) T(x); NB *p = pos.node(); NB *q = p->prev; n->next = p; n->prev = q; q->next = n; p->prev = n; return It(n); } void push_back(const T &x){ insert(end(), x); } };
struct Item { int a; float f; int c; };
struct S { char pad[0x1200]; List<Item> l; };
extern "C" void func_088687A4(struct S *s, int a, float f, int c){ if (a < 0 || f < 0.0f) return; Item it; it.a = a; it.f = f; it.c = c; s->l.push_back(it); }

