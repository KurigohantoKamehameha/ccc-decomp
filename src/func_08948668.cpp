/* 0x08948668 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct PP { char pad[0x1C0]; unsigned char a, b, c, d; };
struct PS { int x; struct PP *p; };
static inline void sa(struct PS *s, unsigned char v){ s->p->a = v; }
static inline void sb(struct PS *s, unsigned char v){ s->p->b = v; }
static inline void sc(struct PS *s, unsigned char v){ s->p->c = v; }
static inline void sd(struct PS *s, unsigned char v){ s->p->d = v; }
extern "C" void func_08948668(struct PS *s, unsigned char v){ sa(s, v); sb(s, v); sc(s, v); sd(s, v); }
