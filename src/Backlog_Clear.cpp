extern "C" void *Backlog_Get(void);
extern "C" void Backlog_ClearFlag(void *);

extern "C" void Backlog_Clear(void)
{
    void *p = Backlog_Get();
    if (p)
        Backlog_ClearFlag(p);
}
