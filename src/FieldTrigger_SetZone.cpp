extern "C" int AreaTrigger_SetZone(int);

extern "C" void FieldTrigger_SetZone(int a)
{
    AreaTrigger_SetZone(a);
}
