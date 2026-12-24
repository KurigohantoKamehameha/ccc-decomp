#include "game/title_screen.h"
#include "game/mob_funcs.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/sound_funcs.h"
#include "game/system_dialog_funcs.h"
#include "game/title_funcs.h"
#include "game/layout_funcs.h"
#include "game/sound_globals.h"
#include "game/system_dialog_globals.h"

struct SaveSlot {
    char pad0[0x48];
    char data[1];
};

struct SaveMenu {
    char pad0[0x48];
    SaveSlot *slot;
};

void Title_UpdateLoadSave(Title *shop)
{
    switch (shop->installState) {
    case 0:
        Mob_Play(shop->mob, -1, 0, 0);
        SaveDialogTask_Request((SaveDialogTask *)((SaveMenu *)g_SystemDialog)->slot, 1);
        shop->installState = 10;
        break;
    case 10:
        if (SystemDialog_IsBusy((SystemDialog *)((SaveMenu *)g_SystemDialog)))
            break;
        if (!SaveDialog_GetResult((SaveDialog *)((SaveMenu *)g_SystemDialog)->slot->data, 0)) {
            Save_LoadFromDialog();
            shop->installState = 60;
            Title_StartFade(shop, 0, 0xFF, 0x1E);
            Sound_StopVoiceById((int)g_Sound, 0, 0x1E);
            int bgm = shop->bgm;
            Sound_ReleaseSe((int)g_Sound, bgm, 0x1A);
        } else {
            Mob_Play(shop->mob, -1, 7, 0);
            shop->installState = 50;
        }
        break;
    case 50:
        if (shop->mob->flags & 2)
            shop->state = 0;
        break;
    case 60:
        if (++shop->fadeFrame == shop->fadeFrames) {
            shop->installState = 61;
            shop->flags |= 1;
        }
        break;
    case 61:
        break;
    }
}
