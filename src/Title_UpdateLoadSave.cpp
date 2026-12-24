#include "game/funcs.h"
#include "game/title_screen.h"
struct MobView {
    unsigned int flags;
};
struct SaveSlot {
    char pad0[0x48];
    char data[1];
};
struct SaveMenu {
    char pad0[0x48];
    SaveSlot *slot;
};

extern "C" SaveMenu *g_SystemDialog;
extern "C" void *g_Sound;
extern "C" void SaveDialogTask_Request(SaveSlot *, int);
extern "C" int SystemDialog_IsBusy(SaveMenu *);
extern "C" int SaveDialog_GetResult(void *, int);
extern "C" void Save_LoadFromDialog(void);
extern "C" void Title_StartFade(Title *, int, int, int);
extern "C" void Sound_StopVoiceById(void *, int, int);
extern "C" void Sound_ReleaseSe(void *, int, int);

extern "C" void Title_UpdateLoadSave(Title *shop)
{
    switch (shop->installState) {
    case 0:
        Mob_Play((int)(shop->mob), -1, 0, 0);
        SaveDialogTask_Request(g_SystemDialog->slot, 1);
        shop->installState = 10;
        break;
    case 10:
        if (SystemDialog_IsBusy(g_SystemDialog)) break;
        if (!SaveDialog_GetResult(g_SystemDialog->slot->data, 0)) {
            Save_LoadFromDialog();
            shop->installState = 60;
            Title_StartFade(shop, 0, 0xFF, 0x1E);
            Sound_StopVoiceById(g_Sound, 0, 0x1E);
            int bgm = shop->bgm;
            Sound_ReleaseSe(g_Sound, bgm, 0x1A);
        } else {
            Mob_Play((int)(shop->mob), -1, 7, 0);
            shop->installState = 50;
        }
        break;
    case 50:
        if (shop->mob->flags & 2) shop->state = 0;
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
