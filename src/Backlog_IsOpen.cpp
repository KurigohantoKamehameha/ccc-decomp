extern "C" int Backlog_Get();
extern "C" int Backlog_IsShown(int);

extern "C" int Backlog_IsOpen(void)
{
    int r0 = Backlog_Get();
    if (r0 == 0) {
        return 0;
    }
    int r1 = Backlog_IsShown(r0);
    return r1;
}
