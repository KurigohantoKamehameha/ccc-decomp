struct EquipEntry;
extern "C" int Equip_GetSlot1(void *, int, int, int);
extern "C" int Equip_GetBoostedMp(void *, int);

extern "C" int Equip_GetBoostedMpSlot1(EquipEntry *equipEntry, int b, int c, int d)
{
    return Equip_GetBoostedMp(equipEntry, Equip_GetSlot1(equipEntry, b, c, d));
}
