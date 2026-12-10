struct V3 { float x, y, z; };
struct O { int a; char b0 : 2; char b2 : 1; char p[3]; struct V3 f8; };
void func_089441E8(struct O *); char *func_089441FC(int, int, void *); void func_08944210(struct O *, int, int);
void func_08946540(struct O *o, int k){ func_089441E8(o); if (k) { struct V3 *src = (struct V3 *)(func_089441FC(k, 0x14, 0) + 8); o->f8 = *src; if (o->f8.x != 0.0f || o->f8.y != 0.0f || o->f8.z != 0.0f) o->b2 = 1; func_08944210(o, k, 0x14); } }
