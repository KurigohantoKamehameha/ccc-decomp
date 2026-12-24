extern "C" int Field_ReleaseLevelData();
extern "C" int Field_ReleaseLevelPak();

extern "C" void Field_ReleaseLevel(void)
{
    Field_ReleaseLevelData();
    Field_ReleaseLevelPak();
}
