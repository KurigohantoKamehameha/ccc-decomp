extern "C" int AreaTrigger_ClearCurrent();

extern "C" void FieldTrigger_ClearCurrent(void)
{
    AreaTrigger_ClearCurrent();
}
