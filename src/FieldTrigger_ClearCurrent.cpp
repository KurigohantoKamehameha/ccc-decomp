extern "C" int AreaTrigger_ClearCurrent(int, int, int, int);

extern "C" int FieldTrigger_ClearCurrent(int a, int b, int c, int d)
{
    return AreaTrigger_ClearCurrent(a, b, c, d);
}
