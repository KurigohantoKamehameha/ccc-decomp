struct VE { char pad[0x1C]; unsigned char f; char p[3]; };
struct V { struct VE *e; unsigned n; };
extern "C" int Trail_CountActive(struct V *v){ int c = 0; for (unsigned i = 0; i < v->n; i++) if (v->e[i].f) c++; return c; }
