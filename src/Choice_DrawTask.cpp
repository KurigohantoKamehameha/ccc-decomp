extern "C" int Choice_DrawAll(int, int, int, int);

extern "C" int Choice_DrawTask(int a, int b, int c, int d)
{
    return Choice_DrawAll(a, b, c, d);
}
