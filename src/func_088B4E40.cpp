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
extern "C" SaveMenu *D_08A29B10;
extern "C" void *g_Sound;
extern "C" void func_08914454(SaveSlot *, int);
extern "C" int func_08914714(SaveMenu *);
extern "C" int func_089153CC(void *, int);
extern "C" void func_0880731C(void);
extern "C" void func_088B53E0(Shop *, int, int, int);
extern "C" void Sound_StopVoiceById(void *, int, int);
extern "C" void func_08912388(void *, int, int);

extern "C" void func_088B4E40(Shop *shop)
{
    switch (shop->state) {
    case 0:
        Mob_Play((int)(shop->mob), -1, 0, 0);
        func_08914454(D_08A29B10->slot, 1);
        shop->state = 10;
        break;
    case 10:
        if (func_08914714(D_08A29B10)) break;
        if (!func_089153CC(D_08A29B10->slot->data, 0)) {
            func_0880731C();
            shop->state = 60;
            func_088B53E0(shop, 0, 0xFF, 0x1E);
            Sound_StopVoiceById(g_Sound, 0, 0x1E);
            int bgm = shop->bgm;
            func_08912388(g_Sound, bgm, 0x1A);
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
