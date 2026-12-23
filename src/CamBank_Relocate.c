#include "game/cam_bank.h"

typedef struct It { int key; int val; } It;

int PackFile_GetData(void *, int);
void CamAnim_Relocate(int);
const char *PackFile_GetName(void *, int);
int atoi(const char *);
void CamBank_Relocate(CamBank *s)
{
    int i;
    if (s == 0) return;
    for (i = 0; i < s->count; i++) {
        ((It *)s->items)[i].key = PackFile_GetData(s->file, i);
        if (((It *)s->items)[i].key) {
            CamAnim_Relocate(((It *)s->items)[i].key);
            ((It *)s->items)[i].val = atoi(PackFile_GetName(s->file, i));
        }
    }
}
