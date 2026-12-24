extern "C" int TitleScene_Create();
extern "C" int TitleScene_Open();

extern "C" int TitleState_Open(void)
{
    int r0 = TitleScene_Create();
    if (r0 == 0) {
        return 0;
    }
    TitleScene_Open();
    return 0x1;
}
