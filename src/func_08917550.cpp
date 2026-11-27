/* 0x08917550 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0x3C]; int f3C; };
extern "C" int func_08916E4C(int, void*);
extern "C" int func_089175E8(S1*, int);
extern "C" int func_08917550(S1* p0){ int l0; func_08916E4C(p0->f3C, (&l0)); if ((l0 & 0x20) == 0) { return 0; } func_089175E8(p0, 0xFF); return 0x1; }
