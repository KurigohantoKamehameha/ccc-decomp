int func_0882970C(void *, int, int);
int func_08828638(void *p, int a)
{
    int r[4] = { -1, -1, -1, -1 };
    int i, n = 0;
    for (i = 0; i < 4; i++) {
        r[i] = func_0882970C(p, i, a);
        if (r[i] != -1)
            n++;
    }
    return n;
}
