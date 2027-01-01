#include "game/ref.h"
#include "game/addr.h"

extern int D_08A2B7F8;
struct In { char pad[16]; unsigned char d[1]; };
#ifdef CCC_BIG_ENDIAN
struct H { char p[0x20]; long long f20; char p2[0x30]; unsigned f58; char p3[0x40]; int f9C; };
#else
struct H { char p[0x20]; int f20; char p2[0x34]; unsigned f58; char p3[0x40]; int f9C; };
#endif
extern int func_08980B88(struct In *), func_0898625C(Addr), func_08986D70(int, struct In *, int);
struct R { int f0, f4; REF(struct H) f8; };
int func_08980EF8(struct R *r, struct In *in, struct H *h, int p)
{
    unsigned n = h->f20 - 16; int k; unsigned char *d;
    int e = func_08980B88(in); d = in->d; if (e) { unsigned char *q = d; int j = 0x655F, w; { unsigned i; i = 0; if (i < n) { w = 0x4115; loop: *q++ ^= j; j *= w; i++; if (i < n) goto loop; } } }
    if (D_08A2B7F8 != 0 && h->f58 != 0 && h->f9C != 0) { unsigned v = h->f58, c = 0xDEADBEEF, m = n; unsigned char *q = in->d; while (m--) c = c * 0x301 + *q++; if (v != (c ? ~c : -2)) return 0; }
    k = func_08986D70(p, (struct In *)d, h->f20); r->f0 = k; if (k == 0) { h->f58 = 0; return 0; }
    r->f4 = func_0898625C(k); r->f8 = h;
    return 1;
}
