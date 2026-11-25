/* 0x088E3320 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Matrix stack push: copies the matrix onto the stack if there is room, then applies it. */
struct M { float m[16]; };
extern "C" M D_08AAE900[];
extern "C" M* D_08A29724;
extern "C" void func_088E3204(M*);
extern "C" void func_089999D4(void*, const void*, int);
extern "C" void func_088E3320(M* m){ if (D_08A29724 < D_08AAE900 + 32) { D_08A29724++; func_089999D4(D_08A29724, m, 0x40); func_088E3204(m); } else { func_088E3204(m); } }
