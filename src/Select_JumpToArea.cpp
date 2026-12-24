extern "C" int Select_GetSelectedAreaId();
extern "C" int Select_GetEntryPoint(int);
extern "C" int Field_RequestArea(int, int);

extern "C" int Select_JumpToArea(int p0)
{
    int r0 = Select_GetSelectedAreaId();
    int r1 = Select_GetEntryPoint(p0);
    int r2 = Field_RequestArea(r0, r1);
    return r2;
}
