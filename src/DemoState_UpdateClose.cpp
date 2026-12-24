extern "C" int DemoScene_UpdateClose();
extern "C" int DemoScene_Destroy();

extern "C" int DemoState_UpdateClose(void)
{
    int r0 = DemoScene_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    DemoScene_Destroy();
    return 0x1;
}
