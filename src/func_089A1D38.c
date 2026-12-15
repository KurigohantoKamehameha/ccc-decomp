typedef struct Pair { int a; int b; } Pair;
typedef struct Arr { Pair *p; unsigned int n; } Arr;
void func_089A1E98(Arr *);
extern void *Mem_NewArray(int size);
extern void *memset(void *, int, unsigned int);
int func_089A1D38(Arr *a, unsigned int n)
{
    unsigned int i;
    func_089A1E98(a);
    a->p = Mem_NewArray(n * 8);
    if (a->p == 0) return 0;
    for (i = 0; i < n; i++) {
        memset(&a->p[i], 0, 4);
        a->p[i].b = 0;
    }
    a->n = n;
    return 1;
}
