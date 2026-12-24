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

extern AssetBuffer g_ItemMenuText;
extern char ItemMenu_UpdateOpen_method[1];
extern char ItemMenu_Unload_method[1];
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
        g_ItemMenuText.data = 0;
        g_ItemMenuText.size = 0;
        if (!LayoutRes_Load(D_089B747C, 0x406, (void *)1) ||
            !ResTable_Add(D_089B749C, 0x406) ||
            !TexBank_Load(D_089B74B4, 0x135, 0)) {
            ItemMenu_SetState(menu->sequence, ItemMenu_Unload_method, 0);
        } else {
            ItemMenu_SetPhase(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(D_089B74D0, &g_ItemMenuText.data, &g_ItemMenuText.size)) {
            ItemMenu_SetState(menu->sequence, ItemMenu_Unload_method, 0);
        } else {
            FileRef_Set(&menu->buffer, g_ItemMenuText.data, g_ItemMenuText.size);
            ItemMenu_SetState(menu->sequence, ItemMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
