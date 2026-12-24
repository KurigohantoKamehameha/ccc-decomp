#include "game/screen_state.h"
#include "game/save_menu.h"
#include "game/file_ref_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save_menu_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
typedef struct AssetBuffer {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct MenuFiles {
    const char *layout;
    const char *motion;
    const char *textures;
} MenuFiles;

extern AssetBuffer g_SaveMenuText;
extern MenuFiles g_SaveMenuFiles0, g_SaveMenuFiles1;
extern const char s_interface_save_msg_bin[1];
extern const ScreenStateFunc SaveMenu_Unload_method;
extern const ScreenStateFunc SaveMenu_UpdateOpen_method;

void SaveMenu_LoadAssets(SaveMenu *menu)
{
    int step = menu->state.phase;
    switch (step) {
    case 0: {
        g_SaveMenuText.data = 0;
        g_SaveMenuText.size = 0;
        const char *layout = g_SaveMenuFiles0.layout;
        const char *motion = g_SaveMenuFiles0.motion;
        const char *textures = g_SaveMenuFiles0.textures;
        menu->entryCount = 4;
        if (SaveMenu_HasTwoEntries(menu)) {
            layout = g_SaveMenuFiles1.layout;
            motion = g_SaveMenuFiles1.motion;
            textures = g_SaveMenuFiles1.textures;
            menu->entryCount = 1;
        }
        if (!LayoutRes_Load(layout, 0x405, (void *)1) || !ResTable_Add(motion, 0x405) ||
            !TexBank_Load((char *)textures, 0x133, 0)) {
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        } else {
            SaveMenu_SetPhase(&menu->state, 1);
        }
        break;
    }
    case 1:
        if (!FileRef_Load((int)s_interface_save_msg_bin, (FileRef *)&g_SaveMenuText.data, (int)&g_SaveMenuText.size)) {
            SaveMenu_SetState(&menu->state, SaveMenu_Unload_method, 0);
        } else {
            FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_SaveMenuText.data, g_SaveMenuText.size);
            SaveMenu_SetState(&menu->state, SaveMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
}
