extern "C" int Field_ReleaseResidentData();
extern "C" int Field_ReleaseResidentPak();

extern "C" int Field_ReleaseResident(void)
{
    Field_ReleaseResidentData();
    int r1 = Field_ReleaseResidentPak();
    return r1;
}
