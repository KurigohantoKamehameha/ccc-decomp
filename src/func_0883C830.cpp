/* 0x0883C830 — matches SNC 1.2.7503.0 -O2 CPP. */
struct N { char a[4][0x80]; };
struct S { char pad[0x100]; N nm; };
extern "C" unsigned strlen(const char *);
extern "C" char *func_0883C830(S *s, int i){ if (i >= 0 && i < 4) { N *n = &s->nm; char *p = n->a[i]; if (p && strlen(p)) return p; } return 0; }
