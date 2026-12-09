struct S { char pad[0xC8]; int fC8; };

typedef struct Entry { char data[0xB8]; } Entry;
typedef struct Table { int count; Entry *items; } Table;
extern "C" Table *g_EquipTable;
extern "C" Entry *Equip_GetByIndex(unsigned int id)
{
    unsigned int n = 0;
    int i;
    for (i = 0; i < g_EquipTable->count; i++) {
        if (n == id)
            return &g_EquipTable->items[i];
        n++;
    }
    return 0;
}
