struct V3 { float x, y, z; };
struct O { int a, b; struct V3 f8; struct V3 f14; };
void func_089441E8(struct O *); char *func_089441FC(int, int, void *); void func_08944210(struct O *, int, int);
void func_08944A50(struct O *o, int k){ func_089441E8(o); if (k) { o->f8 = *(struct V3 *)(func_089441FC(k, 0x20, 0) + 8); o->f14 = *(struct V3 *)(func_089441FC(k, 0x20, 0) + 0x14); func_08944210(o, k, 0x20); } }
