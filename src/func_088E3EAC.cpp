/* 0x088E3EAC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Index of the 6-byte entry with a given 16-bit id in a table, or -1. */
struct E { short id; short a, b; };
struct T { int n; E e[1]; };
extern "C" T* func_088E3EA4(void*);
extern "C" int func_088E3EAC(void* a, short id){ T* t = func_088E3EA4(a); if (t) { int n = t->n; E* e = t->e; int i; for (i = 0; i < n; i++) { if (e[i].id == id) return i; } } return -1; }
