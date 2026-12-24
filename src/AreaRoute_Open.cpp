extern "C" int g_AreaRoute;
extern "C" int Mem_New(int);
extern "C" int AreaRoute_Ctor(int);

extern "C" void AreaRoute_Open(void)
{
    if (g_AreaRoute != 0) {
        return;
    }
    int result = Mem_New(0x54);
    if (result == 0) {
        return;
    }
    AreaRoute_Ctor(result);
}
