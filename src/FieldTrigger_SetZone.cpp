extern "C" int AreaTrigger_SetZone(int, int, int, int);

extern "C" void FieldTrigger_SetZone(int a, int b, int c, int d)
{
    AreaTrigger_SetZone(a, b, c, d);
}
