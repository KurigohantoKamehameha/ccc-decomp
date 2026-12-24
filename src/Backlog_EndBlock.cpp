extern "C" void *Backlog_Get(int, int, int, int);
extern "C" void Backlog_AddBreak(void *, int);

extern "C" void Backlog_EndBlock(int a, int b, int c, int d)
{
    void *p = Backlog_Get(a, b, c, d);
    if (p)
        Backlog_AddBreak(p, a);
}
