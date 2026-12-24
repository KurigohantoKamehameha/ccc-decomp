extern "C" int Backlog_CreateInstance(int, int, int, int);

extern "C" void Backlog_Create(int a, int b, int c, int d)
{
    Backlog_CreateInstance(a, b, c, d);
}
