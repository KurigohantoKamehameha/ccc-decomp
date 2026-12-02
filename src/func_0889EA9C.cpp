/* 0x0889EA9C — matches SNC 1.2.7503.0 -O2 CPP. */
struct K { int k; };
struct S { char pad[0x244]; K sub; };
extern "C" int func_0889E4AC(S *, int);
extern "C" int func_0889EA9C(S *s){ K *p = &s->sub; unsigned k = p->k; if ((int)k < 0) return 9; unsigned n = 0; for (int i = 0; i < 9; i++) { if (func_0889E4AC(s, i)) { if (n == k) return i; n++; } } return 9; }

