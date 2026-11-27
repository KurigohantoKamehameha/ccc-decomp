/* 0x088DF3E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct FU { unsigned f; char pad[0x1DC]; int v; };
struct FT { struct FU *u; };
struct FS { char pad[0x4C]; struct FT *t; };
extern "C" void func_088DF3E8(struct FS *s, int v){ struct FT *t = s->t; if (t) { struct FU *u = t->u; if (u) { u->v = v; u->f |= 0x80; } } }
