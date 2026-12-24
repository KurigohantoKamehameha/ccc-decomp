struct PMF {
    int a;
    int b;
};

struct O {
    struct PMF p;
    struct PMF q;
    int c;
};

extern "C" void NameEntry_RestoreState(struct O *s)
{
    struct PMF t = s->p;
    s->p = s->q;
    s->q = t;
    s->c = 0;
}
