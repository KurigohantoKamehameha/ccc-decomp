struct V4 { float x, y, z, w; };
struct M { float m[16]; };
void func_08998A6C(struct V4 *, struct V4 *); void func_08999998(struct V4 *, struct V4 *, float); void func_08999854(struct M *, struct V4 *);
struct M *func_08947020(struct M *out, int unused, struct V4 *q, float a){ struct V4 t = *q; struct V4 u, w; struct M m; func_08998A6C(&u, &t); func_08999998(&w, &u, a); func_08999854(&m, &w); *out = m; return out; }
