extern "C" int Field_ReleaseResidentData();
extern "C" int Field_ReleaseResidentPak();

extern "C" void Field_ReleaseResident(void)
{
    Field_ReleaseResidentData();
    Field_ReleaseResidentPak();
}
