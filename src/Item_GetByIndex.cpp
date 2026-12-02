typedef struct Entry228 { char data[228]; } Entry228;
typedef struct Table228 { int count; Entry228 *items; } Table228;
extern "C" Table228 *g_ItemTable;

extern "C" Entry228 *Item_GetByIndex(unsigned int id)
{
    unsigned int n = 0;
    int i;
    for (i = 0; i < g_ItemTable->count; i++) {
        if (n == id)
            return &g_ItemTable->items[i];
        n++;
    }
    return 0;
}
