/* 0x088E72F4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_089BE140[];
extern "C" char D_089BE14C[];
extern "C" char D_08B69B38[];
extern "C" char D_089BE158[];
extern "C" char D_08B69B28[];
extern "C" char D_08B69B48[];
extern "C" char D_089BE164[];
extern "C" int func_088F072C(void*, int, int);
extern "C" int func_088E3E2C(void*, void*);
extern "C" int func_088E403C(void*, int, int);
extern "C" int func_088E72F4(void){ func_088F072C((&D_089BE140), 0x20, 0); func_088F072C((&D_089BE14C), 0x21, 0); func_088E3E2C((&D_08B69B38), (&D_089BE158)); func_088E3E2C((&D_08B69B28), (&D_089BE158)); func_088E3E2C((&D_08B69B48), (&D_089BE164)); func_088E403C((&D_08B69B38), 0x10, 0x10); func_088E403C((&D_08B69B28), 0x10, 0x10); func_088E403C((&D_08B69B48), 0x9, 0x9); return 0x1; }
