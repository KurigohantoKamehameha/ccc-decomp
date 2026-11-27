/* 0x0881FB24 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct V { float x, y, z, w; };
struct S { char pad[0x630]; int m; };
extern "C" void func_08810CE8(void *, struct V *);
extern "C" void func_0881FB24(struct S *s, float x, float y, float z){ struct V v; v.x = x; v.y = y; v.z = z; func_08810CE8(&s->m, &v); }
