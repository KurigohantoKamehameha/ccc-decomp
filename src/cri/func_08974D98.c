struct Toc { char pad00[0x28]; char header[0x178]; int size; };
extern long long func_08983588(void *);
extern int func_0898353C(void *);
extern int func_08974488(int);
extern int func_0898356C(void);

int func_08974D98(struct Toc *toc, int count, int size)
{
    int n;
    if (toc != 0) {
        if (func_08983588(toc->header) == 0)
            return 0;
        n = func_0898353C(toc->header);
        size = toc->size;
    } else {
        n = count;
    }
    n = func_08974488(n) + size;
    return n + func_0898356C() * 28 + 28;
}
