/* 0x089A42FC — matches SNC 1.2.7503.0 -O2 CPP. */
struct O;
typedef void (O::*Fn)();
struct H { Fn cur; Fn prev; int x; };
extern "C" void func_089A42FC(struct H *h, const Fn *f, bool force){ bool eq = h->cur == *f; bool ch = !eq; if (force) ch = true; if (ch) { h->prev = h->cur; h->cur = *f; h->x = 0; } }

