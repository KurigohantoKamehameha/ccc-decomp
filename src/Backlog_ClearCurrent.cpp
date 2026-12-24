extern "C" void *Backlog_Get(void);
extern "C" void Backlog_ClearLines(void *);

extern "C" void Backlog_ClearCurrent(void)
{
    void *p = Backlog_Get();
    if (p)
        Backlog_ClearLines(p);
}
