struct Select;
extern "C" int Select_GetSelectedAreaId();
extern "C" int Select_GetEntryPoint(int);
extern "C" int Field_RequestArea(int, int);

extern "C" void Select_JumpToArea(Select *select)
{
    int r0 = Select_GetSelectedAreaId();
    int r1 = Select_GetEntryPoint((int)select);
    Field_RequestArea(r0, r1);
}
