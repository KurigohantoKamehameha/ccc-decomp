extern "C" void *Backlog_Get(int);
extern "C" void Backlog_SetBuffer(void *, int);

extern "C" void Backlog_SetCurrentBuffer(int a)
{
    void *p = Backlog_Get(a);
    if (p)
        Backlog_SetBuffer(p, a);
}
