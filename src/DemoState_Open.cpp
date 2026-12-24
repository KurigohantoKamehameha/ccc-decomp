extern "C" int DemoScene_Create();
extern "C" int DemoScene_Open();

extern "C" int DemoState_Open(void)
{
    int r0 = DemoScene_Create();
    if (r0 == 0) {
        return 0;
    }
    DemoScene_Open();
    return 0x1;
}
