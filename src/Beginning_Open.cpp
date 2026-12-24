extern "C" int g_Beginning;
extern "C" int Mem_New(int);
extern "C" int Beginning_Ctor(int);

extern "C" void Beginning_Open(void)
{
    if (g_Beginning != 0) {
        return;
    }
    int r0 = Mem_New(0x54);
    if (r0 == 0) {
        return;
    }
    Beginning_Ctor(r0);
    return;
}
