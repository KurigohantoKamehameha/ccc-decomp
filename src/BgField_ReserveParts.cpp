extern "C" int BgPartList_Reserve(int, int);
extern "C" int BgAnimPartList_Reserve(int, int);

extern "C" int BgField_ReserveParts(int p0)
{
    BgPartList_Reserve((p0 + 336), 0x80);
    int r1 = BgAnimPartList_Reserve((p0 + 348), 0x20);
    return r1;
}
