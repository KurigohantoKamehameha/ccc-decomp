extern "C" int AreaTrigger_SetZone(int, int, int, int);

extern "C" int FieldTrigger_SetZone(int a, int b, int c, int d)
{
    return AreaTrigger_SetZone(a, b, c, d);
}
