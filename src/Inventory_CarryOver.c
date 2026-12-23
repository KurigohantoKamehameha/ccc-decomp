typedef struct { int flags, count; } Item;
typedef struct { int count; } Equip;
extern Equip *g_EquipTable;
extern const int D_089A78D4[48];
extern int Item_Count(void), ItemParam_IndexOf(int, int);
extern void *memcpy(void *, const void *, unsigned int);
void Inventory_CarryOver(Item *dst, const Item *src)
{
    int count = Item_Count();
    int end = count + g_EquipTable->count;
    int i;
    int codes[48];
    for (i = count; i < end; i++)
        dst[i] = src[i];
    memcpy(codes, D_089A78D4, sizeof(codes));
    for (i = 0; i < 48; i++) {
        int index = ItemParam_IndexOf(codes[i] >> 16, codes[i] & 0xFFFF);
        if (src[index].count > 0) {
            dst[index] = src[index];
            dst[index].count = 1;
        }
    }
}
