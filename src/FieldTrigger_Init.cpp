extern "C" int AreaTrigger_Reset(int, int, int, int);

extern "C" void FieldTrigger_Init(int a, int b, int c, int d)
{
    AreaTrigger_Reset(a, b, c, d);
}
