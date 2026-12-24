extern "C" int Backlog_CreateInstance(int, int, int, int);

extern "C" int Backlog_Create(int a, int b, int c, int d)
{
    return Backlog_CreateInstance(a, b, c, d);
}
