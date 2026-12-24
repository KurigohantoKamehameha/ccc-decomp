extern "C" int AreaTrigger_Reset(int, int, int, int);

extern "C" int FieldTrigger_Reset(int a, int b, int c, int d)
{
    return AreaTrigger_Reset(a, b, c, d);
}
