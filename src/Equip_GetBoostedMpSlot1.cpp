extern "C" int Equip_GetSlot1(void *, int, int, int);
extern "C" int Equip_GetBoostedMp(void *, int);

extern "C" int Equip_GetBoostedMpSlot1(void *a, int b, int c, int d)
{
    return Equip_GetBoostedMp(a, Equip_GetSlot1(a, b, c, d));
}
