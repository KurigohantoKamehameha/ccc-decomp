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
extern char s_interface_option_msg_bin[1];
extern char s_interface_option_0000_dat[1];
extern char s_interface_option_0001_dat[1];
extern char s_interface_option_0000_mob[1];
extern char s_interface_option_0001_mob[1];
extern char s_interface_option_option_00_txb[1];
extern void OptionMenu_SetState(void *, char *, int);
extern void OptionMenu_SetPhase(void *, int);

void OptionMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0:
        g_OptionMenuText.data = 0;
        g_OptionMenuText.size = 0;
        if (!LayoutRes_Load(s_interface_option_0000_dat, 0x415, (void *)1) ||
            !LayoutRes_Load(s_interface_option_0001_dat, 0x416, (void *)1) ||
            !ResTable_Add(s_interface_option_0000_mob, 0x415) ||
            !ResTable_Add(s_interface_option_0001_mob, 0x416) ||
            !TexBank_Load(s_interface_option_option_00_txb, 0x13B, 0)) {
            OptionMenu_SetState(menu->sequence, OptionMenu_Unload_method, 0);
        } else {
            OptionMenu_SetPhase(menu->sequence, 1);
        }
        break;
    case 1:
        if (!FileRef_Load(s_interface_option_msg_bin, &g_OptionMenuText.data, &g_OptionMenuText.size)) {
            OptionMenu_SetState(menu->sequence, OptionMenu_Unload_method, 0);
        } else {
            FileRef_Set(&menu->buffer, g_OptionMenuText.data, g_OptionMenuText.size);
            OptionMenu_SetState(menu->sequence, OptionMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
