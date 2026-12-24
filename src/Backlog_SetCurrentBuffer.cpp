extern "C" void *Backlog_Get(int, int, int, int);
extern "C" void Backlog_SetBuffer(void *, int);

extern "C" void Backlog_SetCurrentBuffer(int a, int b, int c, int d)
{
    void *p = Backlog_Get(a, b, c, d);
    if (p)
        Backlog_SetBuffer(p, a);
}
