extern "C" {
struct S { char p[0x240]; char lay[0xA84]; struct Sub { int a, cur; } sub; };
extern const char *D_08A28F4C[3], *D_08A28F58[3], *D_08A28F64[3];
void Layout_ResetParts(void *); int Layout_FindPart(void *, const char *); void func_088B7804(void *, int, int);
inline void Swap(void *l, const char *a, const char *b) { int x = Layout_FindPart(l, a); int y = Layout_FindPart(l, b); func_088B7804(l, x, y); }
void func_088A6330(S *s)
{
    S::Sub *q = &s->sub;
    int cur = q->cur;
    int nx = cur + 1;
    int next = 0;
    bool ok = nx < 3;
    char *l = s->lay;
    if (ok)
        next = nx;
    Layout_ResetParts(l);
    if (cur == 1) {
        Swap(l, D_08A28F4C[1], D_08A28F4C[next]);
        Swap(l, D_08A28F4C[0], D_08A28F4C[cur]);
        Swap(l, D_08A28F58[1], D_08A28F58[next]);
        Swap(l, D_08A28F58[0], D_08A28F58[cur]);
        Swap(l, D_08A28F64[1], D_08A28F64[next]);
        Swap(l, D_08A28F64[0], D_08A28F64[cur]);
    } else {
        Swap(l, D_08A28F4C[0], D_08A28F4C[cur]);
        Swap(l, D_08A28F4C[1], D_08A28F4C[next]);
        Swap(l, D_08A28F58[0], D_08A28F58[cur]);
        Swap(l, D_08A28F58[1], D_08A28F58[next]);
        Swap(l, D_08A28F64[0], D_08A28F64[cur]);
        Swap(l, D_08A28F64[1], D_08A28F64[next]);
    }
}
}
