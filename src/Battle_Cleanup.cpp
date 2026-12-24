#include "game/funcs.h"
extern "C" {
#include "game/battle.h"

extern void *g_BattleFadeEffect;
extern void *g_Camera;
extern int g_Sound;
void BattleFade_Dtor(void *, int);
void BattleMenu_Dtor(struct BattleHud *, int);
void Sound_StopVoice(int, int, int);
void BattleUnit_Dtor(BattleUnit *, int);
void Script_Dtor(int, int);
void Battle_CleanupStub(Battle *);
void Battle_CloseEffects(Battle *);
void Field_SetBattleParam(void *);
void Field_RecordPerfectBattle(void *);
void Field_SetEnabled(int, int);
void GameCamera_SetRoll(void *, float);
void GameCamera_StartRollStep(void *, float, int);
void CharaData_FreeAll(void);

void Battle_Cleanup(Battle *battle)
{
    if (g_BattleFadeEffect) {
        BattleFade_Dtor(g_BattleFadeEffect, 3);
        g_BattleFadeEffect = 0;
    }
    if (battle->hud) {
        BattleMenu_Dtor(battle->hud, 3);
        battle->hud = 0;
    }
    if (battle->savedTrack != -1)
        Sound_StopVoice(g_Sound, 0, 0);
    for (int i = 0; i < 4; ++i) {
        if (battle->units[i]) {
            BattleUnit_Dtor(battle->units[i], 3);
            battle->units[i] = 0;
        }
    }
    if (battle->script) {
        Script_Dtor(battle->script, 3);
        battle->script = 0;
    }
    File_Free((int)battle->camera);
    Battle_CleanupStub(battle);
    Battle_CloseEffects(battle);
    Field_SetBattleParam(&battle->battleId);
    Field_RecordPerfectBattle(&battle->outcome);
    Field_SetEnabled(1, 0);
    GameCamera_SetRoll(g_Camera, 0.0f);
    GameCamera_StartRollStep(g_Camera, 0.0f, 0);
    if (!(battle->flags & 4)) {
        if (battle->savedTrack != -1) {
            int play = 1;
            Sound_PlayVoice((void *)(g_Sound), (char *)(battle->savedTrack), 0, play, (void *)(30), 127);
        }
    } else {
        Sound_StopVoice(g_Sound, 0, 0);
        CharaData_FreeAll();
    }
}
}
