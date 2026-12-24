extern "C" int Equip_GetSlot0(void *, int, int, int);
extern "C" int Equip_GetBoostedMp(void *, int);

extern "C" int Equip_GetBoostedMpSlot0(void *a, int b, int c, int d)
{
    return Equip_GetBoostedMp(a, Equip_GetSlot0(a, b, c, d));
}
