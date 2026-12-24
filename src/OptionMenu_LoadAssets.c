#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    char pad[0x850];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
} Menu;

extern AssetBuffer g_OptionMenuText;
extern char OptionMenu_UpdateOpen_method[1];
extern char OptionMenu_Unload_method[1];
extern char D_089B87D8[1];
extern char D_089B8748[1];
extern char D_089B8764[1];
extern char D_089B8780[1];
extern char D_089B879C[1];
extern char D_089B87B8[1];
extern void OptionMenu_SetState(void *, char *, int);
extern void OptionMenu_SetPhase(void *, int);

void OptionMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        g_OptionMenuText.data = 0;
        g_OptionMenuText.size = 0;
        if (!LayoutRes_Load(D_089B8748, 0x415, (void *)1) ||
            !LayoutRes_Load(D_089B8764, 0x416, (void *)1) ||
            !ResTable_Add(D_089B8780, 0x415) ||
            !ResTable_Add(D_089B879C, 0x416) ||
            !TexBank_Load(D_089B87B8, 0x13B, 0)) {
            OptionMenu_SetState(menu->sequence, OptionMenu_Unload_method, 0);
        } else {
            OptionMenu_SetPhase(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(D_089B87D8, &g_OptionMenuText.data, &g_OptionMenuText.size)) {
            OptionMenu_SetState(menu->sequence, OptionMenu_Unload_method, 0);
        } else {
            FileRef_Set(&menu->buffer, g_OptionMenuText.data, g_OptionMenuText.size);
            OptionMenu_SetState(menu->sequence, OptionMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
