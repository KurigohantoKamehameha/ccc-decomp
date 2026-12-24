struct _reent;
struct Tls { int f0; struct _reent *f4; };
extern struct _reent *D_08A2BCA4;
struct _reent *func_0898C344(void)
{
    struct Tls *tls;
    if (tls && tls->f4) return tls->f4;
    return D_08A2BCA4;
}
