/* 0x088BD080 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct E { int val; int key; };
extern "C" struct E D_089BB928[1];
extern "C" int func_088BD080(int a, int b){ int k = (a << 16) | b; for (unsigned i = 0; i < 22; i++) if (k == D_089BB928[i].key) return D_089BB928[i].val; return -1; }
