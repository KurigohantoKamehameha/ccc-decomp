struct V3 { float x, y, z; };
struct V { float x, y, z; int w; V() {} V(float a, float b, float c) : x(a), y(b), z(c) {} V(const V3 &p) : x(p.x), y(p.y), z(p.z) {} };
struct A { char p[0xA40]; V pos; };
struct G { char p[0x330]; V3 pos; char q[0x3BC - 0x33C]; int kind; };
extern "C" G *D_08A27468;
extern "C" A *Actor_FindByKind(int, float); extern "C" int func_089620A8(void); extern "C" void func_0896195C(V *);
extern "C" void func_0895DD6C(void){ V v(0.0f, 0.0f, 0.0f); A *a = Actor_FindByKind(D_08A27468->kind, 0.0f); if (a) v = a->pos; else v = V(D_08A27468->pos); if (func_089620A8()) func_0896195C(&v); }
