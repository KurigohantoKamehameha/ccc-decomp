#include "game/battle_effect_paths.h"

extern void func_0883CB38(int);
extern char *func_0883C830(BattleEffectPaths *, int);
extern void *func_0883FD60(int, int);
extern void func_0883FDC8(void *);
extern int Pak_Request(const char *, unsigned, int, void *(*)(int, int), void (*)(void *));
extern int Pak_PendingCount(void);

void func_0883D2B4(BattleEffectLoader *loader)
{
    switch (loader->state) {
    case 0: {
        func_0883CB38(loader->f68);
        unsigned flags = 0x10;
        int i = 0;
        for (; i < 4; ++i) {
            char *path = func_0883C830(&loader->paths, i);
            if (path) Pak_Request(path, flags, -1, 0, 0);
        }
        ++loader->state;
        break;
    }
    case 1:
        if (!Pak_PendingCount()) loader->state = 2;
        break;
    case 2:
        if (!Pak_PendingCount()) {
            int i = 0;
            for (; i < 4; ++i) {
                char *path = func_0883C830(&loader->paths, i);
                if (path) Pak_Request(path, 0x40000, -1, func_0883FD60, func_0883FDC8);
            }
            ++loader->state;
        }
        break;
    case 3:
        if (!Pak_PendingCount()) ++loader->state;
        break;
    case 4:
        break;
    }
}
