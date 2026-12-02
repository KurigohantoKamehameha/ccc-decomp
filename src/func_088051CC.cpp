/* 0x088051CC — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" int D_089A79F0[1];
extern "C" int D_089A7A00[1];
extern "C" int func_088051CC(int a, int b, int w){ int k = (a << 16) | b; if (w == 0) { for (unsigned i = 0; i < 4; i++) if (D_089A79F0[i] == k) return 1; return 0; } if (w == 1) { for (unsigned i = 0; i < 4; i++) if (D_089A7A00[i] == k) return 1; } return 0; }
