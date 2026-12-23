#include "game/funcs.h"
extern "C" {
#include "game/battle.h"

extern void *D_08A286B8;
extern void *D_08A27468;
extern int g_Sound;
void func_08858F5C(void *, int);
void BattleMenu_Dtor(int, int);
void Sound_StopVoice(int, int, int);
void func_08840294(BattleUnit *, int);
void func_0893A76C(int, int);
void func_0884EBB0(Battle *);
void func_0884EB68(Battle *);
void func_089688B0(void *);
void func_089688E8(void *);
void func_089684E8(int, int);
void func_0882E114(void *, float);
void func_0882E168(void *, float, int);
void func_0881E170(void);

void Battle_Cleanup(Battle *battle)
{
    if (D_08A286B8) {
        func_08858F5C(D_08A286B8, 3);
        D_08A286B8 = 0;
    }
    if (battle->f3E0) {
        BattleMenu_Dtor(battle->f3E0, 3);
        battle->f3E0 = 0;
    }
    if (battle->f31C != -1) Sound_StopVoice(g_Sound, 0, 0);
    for (int i = 0; i < 4; ++i) {
        if (battle->units[i]) {
            func_08840294(battle->units[i], 3);
            battle->units[i] = 0;
        }
    }
    if (battle->fE0) {
        func_0893A76C(battle->fE0, 3);
        battle->fE0 = 0;
    }
    File_Free(battle->f360);
    func_0884EBB0(battle);
    func_0884EB68(battle);
    func_089688B0(&battle->f50);
    func_089688E8(&battle->fC0);
    func_089684E8(1, 0);
    func_0882E114(D_08A27468, 0.0f);
    func_0882E168(D_08A27468, 0.0f, 0);
    if (!(battle->flags & 4)) {
        if (battle->f31C != -1) {
            int play = 1;
            Sound_PlayVoice((void *)(g_Sound), (char *)(battle->f31C), 0, play, (void *)(30), 127);
        }
    } else {
        Sound_StopVoice(g_Sound, 0, 0);
        func_0881E170();
    }
}
}
