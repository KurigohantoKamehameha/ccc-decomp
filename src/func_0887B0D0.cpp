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
extern "C" SaveMenu *D_08A29B10;
extern "C" void func_08914454(SaveSlot *, int);
extern "C" int func_08914714(SaveMenu *);
extern "C" int func_089153CC(void *, int);
extern "C" void func_0880731C(void);

extern "C" void func_0887B0D0(SaveScreen *screen)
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
            func_08914454(D_08A29B10->slot, 1);
            screen->step = 10;
        }
        break;
    case 10:
        if (func_08914714(D_08A29B10)) break;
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
        if (!func_089153CC(D_08A29B10->slot->data, 0)) {
            func_0880731C();
            screen->state = 20;
        }
        screen->active = 0;
        break;
    }
}
