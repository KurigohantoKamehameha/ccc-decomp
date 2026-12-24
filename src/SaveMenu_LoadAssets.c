#include "game/funcs.h"
#include "game/protos.h"
typedef struct {
    void *data;
    unsigned int size;
} AssetBuffer;

typedef struct {
    const char *layout;
    const char *motion;
    const char *textures;
} MenuFiles;

typedef struct {
    char pad[0x140];
    AssetBuffer buffer;
    char gap[4];
    char sequence[0x10];
    int step;
    char pad160[0x148];
    int mode;
} Menu;

extern AssetBuffer g_SaveMenuText;
extern MenuFiles g_SaveMenuFiles0, g_SaveMenuFiles1;
extern const char SaveMenu_Unload_method[1], SaveMenu_UpdateOpen_method[1], s_interface_save_msg_bin[1];
extern int SaveMenu_HasTwoEntries(Menu *);
extern void SaveMenu_SetState(void *, const char *, int);
extern void SaveMenu_SetPhase(void *, int);

void SaveMenu_LoadAssets(Menu *menu)
{
    int step = menu->step;
    switch (step) {
    case 0: {
        g_SaveMenuText.data = 0;
        g_SaveMenuText.size = 0;
        const char *layout = g_SaveMenuFiles0.layout;
        const char *motion = g_SaveMenuFiles0.motion;
        const char *textures = g_SaveMenuFiles0.textures;
        menu->mode = 4;
        if (SaveMenu_HasTwoEntries(menu)) {
            layout = g_SaveMenuFiles1.layout;
            motion = g_SaveMenuFiles1.motion;
            textures = g_SaveMenuFiles1.textures;
            menu->mode = 1;
        }
        if (!LayoutRes_Load(layout, 0x405, 1) ||
            !ResTable_Add(motion, 0x405) ||
            !TexBank_Load(textures, 0x133, 0)) {
            SaveMenu_SetState(menu->sequence, SaveMenu_Unload_method, 0);
        } else {
            SaveMenu_SetPhase(menu->sequence, 1);
        }
        break;
    }
    case 1:
        if (!FileRef_Load(s_interface_save_msg_bin, &g_SaveMenuText.data, &g_SaveMenuText.size)) {
            SaveMenu_SetState(menu->sequence, SaveMenu_Unload_method, 0);
        } else {
            FileRef_Set(&menu->buffer, g_SaveMenuText.data, g_SaveMenuText.size);
            SaveMenu_SetState(menu->sequence, SaveMenu_UpdateOpen_method, 0);
        }
        break;
    }
}
