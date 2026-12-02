struct AV { int *p; unsigned n; };
extern "C" int func_089A3370(struct AV *v, int *out, unsigned i){ if (v->p && i < v->n) { *out = v->p[i]; return 1; } return 0; }
