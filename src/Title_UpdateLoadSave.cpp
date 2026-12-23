#include "game/funcs.h"
struct Mob {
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
struct Shop {
    char pad0[0x48];
    int active;
    char pad4C[0x4];
    int state;
    unsigned int flags;
    char pad58[0x4];
    int bgm;
    Mob *mob;
    char pad64[0x34];
    int frame;
    int frames;
};
extern "C" SaveMenu *g_SystemDialog;
extern "C" void *g_Sound;
extern "C" void SaveDialogTask_Request(SaveSlot *, int);
extern "C" int SystemDialog_IsBusy(SaveMenu *);
extern "C" int SaveDialog_GetMode(void *, int);
extern "C" void Save_LoadFromDialog(void);
extern "C" void Title_StartFade(Shop *, int, int, int);
extern "C" void Sound_StopVoiceById(void *, int, int);
extern "C" void Sound_ReleaseSe(void *, int, int);

extern "C" void Title_UpdateLoadSave(Shop *shop)
{
    switch (shop->state) {
    case 0:
        Mob_Play((int)(shop->mob), -1, 0, 0);
        SaveDialogTask_Request(g_SystemDialog->slot, 1);
        shop->state = 10;
        break;
    case 10:
        if (SystemDialog_IsBusy(g_SystemDialog)) break;
        if (!SaveDialog_GetMode(g_SystemDialog->slot->data, 0)) {
            Save_LoadFromDialog();
            shop->state = 60;
            Title_StartFade(shop, 0, 0xFF, 0x1E);
            Sound_StopVoiceById(g_Sound, 0, 0x1E);
            int bgm = shop->bgm;
            Sound_ReleaseSe(g_Sound, bgm, 0x1A);
        } else {
            Mob_Play((int)(shop->mob), -1, 7, 0);
            shop->state = 50;
        }
        break;
    case 50:
        if (shop->mob->flags & 2) shop->active = 0;
        break;
    case 60:
        if (++shop->frame == shop->frames) {
            shop->state = 61;
            shop->flags |= 1;
        }
        break;
    case 61:
        break;
    }
}
