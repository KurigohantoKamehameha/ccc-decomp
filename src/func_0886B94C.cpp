/* 0x0886B94C — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" void *func_088E1994(unsigned);
inline void *operator new(unsigned n){ return func_088E1994(n); }
inline void *operator new(unsigned, void *p){ return p; }
struct NB { NB *next; NB *prev; };
template<class T> struct Node : NB { T v; };
struct It { NB *p; It(NB *q) : p(q) {} It(const It &o) : p(o.p) {} NB *node() const { return p; } };
template<class T> struct List { NB *head; It end(){ return It(head); } It insert(It pos, const T &x){ Node<T> *n = (Node<T> *)::operator new(sizeof(Node<T>)); new (&n->v) T(x); NB *p = pos.node(); NB *q = p->prev; n->next = p; n->prev = q; q->next = n; p->prev = n; return It(n); } void push_back(const T &x){ insert(end(), x); } };
struct Item { int a; int b; int c; int d; int e; int g; };
struct S { char pad[0x123C]; List<Item> l; };
extern "C" void func_0886B94C(struct S *s, int a, int b, int c, int d, int e, int g){ if (a < 0) return; Item it; it.a = a; it.b = b; it.c = c; it.d = d; it.e = e; it.g = g; s->l.push_back(it); }

