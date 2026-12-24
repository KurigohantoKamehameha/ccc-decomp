extern "C" int AreaTrigger_ClearCurrent(int, int, int, int);

extern "C" void FieldTrigger_ClearCurrent(int a, int b, int c, int d)
{
    AreaTrigger_ClearCurrent(a, b, c, d);
}
