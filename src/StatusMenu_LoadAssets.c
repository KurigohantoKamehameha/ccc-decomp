#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0xF80];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
} Menu;

extern AssetBuffer g_StatusMenuText;
extern char StatusMenu_UpdateOpen_method[1];
extern char StatusMenu_Unload_method[1];
extern char D_089BADF8[1];
extern char D_089BADA4[1];
extern char D_089BADC0[1];
extern char D_089BADDC[1];
extern void StatusMenu_SetState(void *, char *, int);
extern void StatusMenu_SetPhase(void *, int);
extern void CharaAssets_Request(void);

void StatusMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        g_StatusMenuText.data = 0;
        g_StatusMenuText.size = 0;
        CharaAssets_Request();
        if (!LayoutRes_Load(D_089BADA4, 0x407, (void *)1) ||
            !ResTable_Add(D_089BADC0, 0x407) ||
            !TexBank_Load(D_089BADDC, 0x136, 0)) {
            StatusMenu_SetState(menu->sequence, StatusMenu_Unload_method, 0);
        } else {
            StatusMenu_SetPhase(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(D_089BADF8, &g_StatusMenuText.data, &g_StatusMenuText.size)) {
            StatusMenu_SetState(menu->sequence, StatusMenu_Unload_method, 0);
        } else {
            FileRef_Set(&menu->buffer, g_StatusMenuText.data, g_StatusMenuText.size);
            StatusMenu_SetState(menu->sequence, StatusMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
