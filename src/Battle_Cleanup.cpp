extern "C" {
#include "game/battle.h"
#include "game/script_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/battle_fade_funcs.h"
#include "game/battle_menu_funcs.h"
#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/sound_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/camera_globals.h"
#include "game/sound_globals.h"

void Battle_Cleanup(Battle *battle)
{
    if (g_BattleFadeEffect) {
        BattleFade_Dtor((int)g_BattleFadeEffect, 3);
        g_BattleFadeEffect = 0;
    }
    if (battle->hud) {
        BattleMenu_Dtor(battle->hud, 3);
        battle->hud = 0;
    }
    if (battle->savedTrack != -1)
        Sound_StopVoice((Sound *)g_Sound, 0, 0);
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
    File_Free(battle->camera);
    Battle_CleanupStub(battle);
    Battle_CloseEffects(battle);
    Field_SetBattleParam((BattleParam *)&battle->battleId);
    Field_RecordPerfectBattle(&battle->outcome);
    Field_SetEnabled(1, 0);
    GameCamera_SetRoll((GameCamera *)g_Camera, 0.0f);
    GameCamera_StartRollStep((GameCamera *)g_Camera, 0, 0.0f);
    if (!(battle->flags & 4)) {
        if (battle->savedTrack != -1) {
            int play = 1;
            Sound_PlayVoice((SoundView *)g_Sound, (int)(char *)(battle->savedTrack), 0, play, (int)(void *)(30), 127);
        }
    } else {
        Sound_StopVoice((Sound *)g_Sound, 0, 0);
        CharaData_FreeAll();
    }
}
}
