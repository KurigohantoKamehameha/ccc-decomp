#include "game/save.h"

extern "C" {
typedef struct Equip
{
    int count;
} Equip;

extern Equip *g_EquipTable;
extern int Item_Count(void);
extern void *Equip_GetByIndex(int);

void *Equip_GetOwnedAt(int n, int *count)
{
    int base = Item_Count();
    int end = base + g_EquipTable->count;
    int i, k = 0;
    for (i = base; i < end; i++) {
        if (g_Save.inv[i].count) {
            void *e = Equip_GetByIndex(i - base);
            if (e) {
                if (k == n) {
                    if (count)
                        *count = g_Save.inv[i].count;
                    return e;
                }
                k++;
            }
        }
    }
    return 0;
}
}
