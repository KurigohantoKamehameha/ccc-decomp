/* 0x0883DE3C — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct Y { char pad[0x1C0]; unsigned char b; };
struct Z { struct Y *y; };
static inline void set(struct Y *y, unsigned char v){ if (y) y->b = v; }
extern "C" void func_0883DE3C(struct Z **p, unsigned char v){ if (*p) set((*p)->y, v); }
