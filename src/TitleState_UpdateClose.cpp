extern "C" int TitleScene_UpdateClose();
extern "C" int TitleScene_Destroy();

extern "C" int TitleState_UpdateClose(void)
{
    int r0 = TitleScene_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    TitleScene_Destroy();
    return 0x1;
}
