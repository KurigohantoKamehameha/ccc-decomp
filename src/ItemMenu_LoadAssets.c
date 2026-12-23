#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0xA80];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
} Menu;

extern AssetBuffer D_08B64FF8;
extern char D_089B73A0[1];
extern char D_089B73C0[1];
extern char D_089B74D0[1];
extern char D_089B747C[1];
extern char D_089B749C[1];
extern char D_089B74B4[1];
extern void ItemMenu_SetState(void *, char *, int);
extern void ItemMenu_SetPhase(void *, int);

void ItemMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        D_08B64FF8.data = 0;
        D_08B64FF8.size = 0;
        if (!LayoutRes_Load(D_089B747C, 0x406, (void *)1) ||
            !ResTable_Add(D_089B749C, 0x406) ||
            !TexBank_Load(D_089B74B4, 0x135, 0)) {
            ItemMenu_SetState(menu->sequence, D_089B73C0, 0);
        } else {
            ItemMenu_SetPhase(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(D_089B74D0, &D_08B64FF8.data, &D_08B64FF8.size)) {
            ItemMenu_SetState(menu->sequence, D_089B73C0, 0);
        } else {
            FileRef_Set(&menu->buffer, D_08B64FF8.data, D_08B64FF8.size);
            ItemMenu_SetState(menu->sequence, D_089B73A0, 0);
        }
        break;
    }
}
