/* 0x088D56B8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct S1;
struct S1 { char pad0[0xCD]; unsigned char fCD; char padCE[0x2]; int fD0; };
extern "C" char D_089BD5E0[1];
extern "C" int func_088B69F4(void*);
extern "C" int func_089564D0(int);
extern "C" int func_0895668C(int);
extern "C" int func_0890C958(int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E46E4(int);
extern "C" int func_089A4BF8(void*, void*, int);
extern "C" int func_088D56B8(S1* p0){ func_088B69F4(((char*)p0 + 80)); if (!(p0->fCD == 0)) { func_089564D0(p0->fCD); } if (!(p0->fD0 == 0)) { func_0895668C(p0->fD0); func_0890C958(p0->fD0); p0->fD0 = 0; } func_088F06EC(0x18F); func_088E5754(0x41A); func_088E46E4(0x410); int r7 = func_089A4BF8(((char*)p0 + 176), (&D_089BD5E0), 0); return r7; }
