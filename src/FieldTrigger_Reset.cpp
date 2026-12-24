extern "C" int AreaTrigger_Reset();

extern "C" void FieldTrigger_Reset(void)
{
    AreaTrigger_Reset();
}
