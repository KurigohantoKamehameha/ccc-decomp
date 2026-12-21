struct S { char p[0x17C]; union { int n; unsigned int u; }; };
extern "C" void func_08843434(S *, int);
extern "C" void func_0886D178(S *s, unsigned char all)
{
    int r = 0;
    if (s->n > 0) {
        r = 1;
        s->u--;
        if (all)
            s->n = 0;
    }
    if (r && s->n == 0)
        func_08843434(s, 4);
}
