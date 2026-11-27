/* 0x0888CE4C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct V { float x, y, z, w; };
extern "C" void func_088B7470(void *, struct V *);
extern "C" void func_088B69F4(void *);
extern "C" void func_0888CE4C(void *s){ struct V v; v.x = 0.0f; v.y = 0.0f; func_088B7470(s, &v); func_088B69F4(s); }
