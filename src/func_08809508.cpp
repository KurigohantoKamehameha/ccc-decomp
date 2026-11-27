/* 0x08809508 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct V { float x, y, z; };
extern "C" void func_0880952C(void *, float, float, float);
extern "C" void func_08809508(void *a, struct V *v){ func_0880952C(a, v->x, v->y, v->z); }
