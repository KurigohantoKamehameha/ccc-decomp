extern "C" int Backlog_DestroyInstance(int, int, int, int);

extern "C" int Backlog_Destroy(int a, int b, int c, int d)
{
    return Backlog_DestroyInstance(a, b, c, d);
}
