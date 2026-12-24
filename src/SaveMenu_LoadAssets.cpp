#include "game/funcs.h"
#include "game/protos.h"
#include "game/save_menu.h"

extern "C" {
typedef struct AssetBuffer
{
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct MenuFiles
{
    const char *layout;
    const char *motion;
    const char *textures;
} MenuFiles;

extern AssetBuffer g_SaveMenuText;
extern MenuFiles g_SaveMenuFiles0, g_SaveMenuFiles1;
extern const char SaveMenu_Unload_method[1], SaveMenu_UpdateOpen_method[1], s_interface_save_msg_bin[1];
extern int SaveMenu_HasTwoEntries(SaveMenu *);
extern void SaveMenu_SetState(void *, const char *, int);
extern void SaveMenu_SetPhase(void *, int);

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
        if (!LayoutRes_Load((void *)layout, 0x405, (void *)1) || !ResTable_Add((void *)motion, 0x405) || !TexBank_Load((void *)textures, 0x133, 0)) {
            SaveMenu_SetState(((char *)&menu->state), SaveMenu_Unload_method, 0);
        } else {
            SaveMenu_SetPhase(((char *)&menu->state), 1);
        }
        break;
    }
    case 1:
        if (!FileRef_Load((int)s_interface_save_msg_bin, &g_SaveMenuText.data, (int)&g_SaveMenuText.size)) {
            SaveMenu_SetState(((char *)&menu->state), SaveMenu_Unload_method, 0);
        } else {
            FileRef_Set(((AssetBuffer *)&menu->text), (int)g_SaveMenuText.data, g_SaveMenuText.size);
            SaveMenu_SetState(((char *)&menu->state), SaveMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
}
