struct V { float x, y, z, w; };
struct O { int a; int f4; };
int func_088B9E00(struct O *, int); void func_088E4D58(int, int, struct V *);
int func_088BA104(struct O *o, int k, struct V *out){ struct V v; int i = func_088B9E00(o, k); if (i < 0) return 0; v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; func_088E4D58(o->f4, i, &v); out->x = v.x; out->y = v.y; return 1; }
