#include "game/ref.h"

typedef long long ll; typedef unsigned u32;
typedef struct File { int f0, f4; ll f8; REF(char) f10; u32 f14; u32 f18; u32 f1C; ll f20; } F;
extern ll func_0897EA68(F *);
#ifdef CCC_BIG_ENDIAN
extern ll func_0897EC10(F *, ll, ll, char *, ll);
#else
extern int func_0897EC10(F *, ll, ll, char *, ll);
#endif
extern int func_08984614(char *, int, char *, int);
ll func_0897ECA8(F *s, ll want, char *buf, ll cap)
{
    char *out = buf; ll total = 0;
    ll rem; u32 m; u32 avail; ll k;
    rem = s->f8 - func_0897EA68(s);
    m = rem > want ? want : rem;
    avail = s->f18 - s->f1C;
    want = m;
    if (avail != 0) {
        u32 c; if (avail < want) c = avail; else c = want;
        func_08984614(buf, cap, s->f10 + s->f1C, c);
        s->f1C += c; total = c; want -= total; rem -= total;
        if (want == 0) goto done;
        out = buf + c; cap -= total;
    }
    s->f20 += s->f18;
    s->f18 = 0;
    s->f1C = 0;
    if (want >= s->f14) {
        k = func_0897EC10(s, s->f20, want, out, cap);
        if (k != 0) {
            if (k < 0) return -1;
            total += k;
            s->f20 += k;
        }
    } else {
        m = s->f14 > rem ? rem : s->f14;
        k = func_0897EC10(s, s->f20, m, s->f10, s->f14);
        if (k != 0) {
            if (k < 0) return -1;
            s->f18 = k;
            func_08984614(out, cap, s->f10, want);
            total += want;
            s->f1C = want;
        }
    }
done:
    return total;
}
