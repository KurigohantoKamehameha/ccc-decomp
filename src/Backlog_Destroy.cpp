extern "C" int Backlog_DestroyInstance(int, int, int, int);

extern "C" void Backlog_Destroy(int a, int b, int c, int d)
{
    Backlog_DestroyInstance(a, b, c, d);
}
