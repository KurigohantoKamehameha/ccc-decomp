/* 0x088B71E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct V2 { float x, y; };
struct V3 { float x, y, z, w; };
extern "C" void func_088B7278(void *, void *, struct V3 *);
extern "C" void func_088B71E4(void *a, void *b, struct V2 *p){ struct V3 v; v.x = p->x; v.y = p->y; v.z = 0.0f; func_088B7278(a, b, &v); }
