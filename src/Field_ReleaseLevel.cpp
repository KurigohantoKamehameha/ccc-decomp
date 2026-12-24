extern "C" int Field_ReleaseLevelData();
extern "C" int Field_ReleaseLevelPak();

extern "C" int Field_ReleaseLevel(void)
{
    Field_ReleaseLevelData();
    int r1 = Field_ReleaseLevelPak();
    return r1;
}
