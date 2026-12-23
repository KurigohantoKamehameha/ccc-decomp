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
struct SaveScreen {
    char pad[0x48];
    Mob *left;
    Mob *right;
    int field50;
    int state;
    int field58;
    int active;
    int step;
};
extern "C" SaveMenu *g_SystemDialog;
extern "C" void SaveDialogTask_Request(SaveSlot *, int);
extern "C" int SystemDialog_IsBusy(SaveMenu *);
extern "C" int SaveDialog_GetMode(void *, int);
extern "C" void Save_LoadFromDialog(void);

extern "C" void GameOverMenu_UpdateLoad(SaveScreen *screen)
{
    switch (screen->step) {
    case 0:
        screen->left->flags &= ~1u;
        screen->right->flags &= ~1u;
        Mob_Play((int)(screen->left), -1, 4, 0);
        Mob_Play((int)(screen->right), -1, 5, 0);
        screen->step = 1;
        break;
    case 1:
        if (screen->left->flags & 2) {
            SaveDialogTask_Request(g_SystemDialog->slot, 1);
            screen->step = 10;
        }
        break;
    case 10:
        if (SystemDialog_IsBusy(g_SystemDialog)) break;
        screen->left->flags &= ~1u;
        screen->right->flags &= ~1u;
        Mob_Play((int)(screen->left), -1, 4, 1);
        Mob_Play((int)(screen->right), -1, 5, 1);
        screen->step = 11;
        break;
    case 11:
        if (!(screen->left->flags & 2)) break;
        screen->right->flags |= 1;
        Mob_Play((int)(screen->right), -1, 3, 0);
        if (!SaveDialog_GetMode(g_SystemDialog->slot->data, 0)) {
            Save_LoadFromDialog();
            screen->state = 20;
        }
        screen->active = 0;
        break;
    }
}
