struct S { void *a; void *b; };
extern "C" {
int func_08918508(void *);
int func_08917548(void *);
int func_08918470(void *, int *);
int func_089175C8(void *, int *);
extern int D_08ADFD54;
}
inline int GetRange(int d) {
    int r;
    if (d >= -(D_08ADFD54 * 2) && d <= D_08ADFD54 * 4) r = 1;
    else if (d > D_08ADFD54 * 4) r = 2;
    else r = 4;
    return r;
}
extern "C" int func_08916C00(struct S *s) {
    int x, y, r;
    if (!s->b) r = 1;
    else if (!func_08918508(s->b) || !func_08917548(s->a)) r = 1;
    else {
        func_08918470(s->b, &x);
        func_089175C8(s->a, &y);
        r = GetRange(x - y);
    }
    return r;
}
