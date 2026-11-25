/* 0x088E3C04 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Binds an animation source: stores it, takes its frame table and copies a type-3 table (h2 words) into the object. */
struct H { unsigned short h0, h2; int pad[2]; void* fC; };
struct Src { int pad[3]; H* fC; };
struct Obj { int w[256]; int f400; int f404; void* f408; Src* f40C; };
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" void func_088E3C04(Obj* o, Src* s){ o->f40C = s; o->f408 = s->fC->fC; if (s->fC) { H* h = s->fC; unsigned short n = h->h2; if (h->h0 >= 3 && h->h0 < 4) memcpy(o, h->fC, n << 2); } }
