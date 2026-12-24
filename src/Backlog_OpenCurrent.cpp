extern "C" void *Backlog_Get(void);
extern "C" void Backlog_Open(void *);

extern "C" void Backlog_OpenCurrent(void)
{
    void *p = Backlog_Get();
    if (p)
        Backlog_Open(p);
}
