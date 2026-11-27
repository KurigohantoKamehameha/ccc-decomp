/* 0x08919A54 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct V { float x, y, z; };
extern "C" void func_089992E8(float, float);
extern "C" void func_08919A54(struct V *v){ func_089992E8(v->x, v->z); }
