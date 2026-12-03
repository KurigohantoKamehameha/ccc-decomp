typedef struct Q { char pad[0xEC]; unsigned int fEC; } Q;
typedef struct P { char pad[8]; Q *q; } P;
P *func_088DB4C8(void *, int);
void func_088DB2B4(P *);
int func_088DB59C(void *a, int k)
{
    P *p = func_088DB4C8(a, k);
    if (p) {
        if (k) p->q->fEC |= 0x40020; else p->q->fEC |= 0x200020;
        func_088DB2B4(p);
        return 1;
    }
    return 0;
}
