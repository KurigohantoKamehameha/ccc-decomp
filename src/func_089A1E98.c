typedef struct H { void *p; unsigned int n; } H;
void func_089A1F84(H *, int);
void func_088E1B68(void *);
void func_089A1E98(H *h)
{
    long long i;
    if (!h->p) return;
    for (i = h->n - 1; i >= 0; i--) func_089A1F84(h, i);
    func_088E1B68(h->p);
    h->p = 0;
}
