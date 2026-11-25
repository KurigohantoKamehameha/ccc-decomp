/* 0x08908CB8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Maps a sound block type (0-3) to a format code (1, 0, 2, 3), -1 otherwise. */
struct H { unsigned short h0; };
extern "C" int func_08908CB8(H* h){ int r = -1; if (h) { switch (h->h0) { case 0: r = 1; break; case 1: r = 0; break; case 2: r = 2; break; case 3: r = 3; break; } } return r; }
