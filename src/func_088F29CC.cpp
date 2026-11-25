/* 0x088F29CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Lookup in a key/value array; NULL if absent. */
struct P { void* v; int key; };
struct M { int a; P* items; int count; };
extern "C" void* func_088F29CC(M* m, int key){ int i; if (m) { for (i = 0; i < m->count; i++) { if (m->items[i].key == key) return m->items[i].v; } } return 0; }
