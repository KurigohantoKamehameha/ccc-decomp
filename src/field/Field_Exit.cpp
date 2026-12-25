extern "C" int Field_Destroy();
extern "C" int Field_GetSkipNext();
extern "C" int GameFlow_Get();
extern "C" int GameFlow_RequestNext(int);
extern "C" int Field_SetSkipNext(int);

extern "C" int Field_Exit(void)
{
    Field_Destroy();
    int r1 = Field_GetSkipNext();
    if (!(r1 == 0)) {
        int r4 = Field_SetSkipNext(0);
        return r4;
    }
    int r2 = GameFlow_Get();
    int r3 = GameFlow_RequestNext(r2);
    return r3;
}
