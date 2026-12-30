#include "game/atrac.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/sound_funcs.h"
#include "game/battle_fade_globals.h"
#include "game/sound_globals.h"

struct BattleReference {
    Battle *pointer;

    BattleReference(Battle *value) : pointer(value) {}
};

void Battle_StartHouguFieldEnd(Battle *battle)
{
    battle->timeFlags |= 1;
    battle->freezeFrames = 10;
    g_BattleFadeEffect->time = 0;
    g_BattleFadeEffect->length = 5;
    g_BattleFadeEffect->from = 0xFFFFFF;
    g_BattleFadeEffect->to = -1;
    g_BattleFadeEffect->blend = -1;

    Sound *sound = g_Sound;
    Atrac *stream = &(*(Atrac *)&sound->channels);
    if (stream->voiceId != battle->track) {
        BattleReference saved(battle);
        int fadeTicks = 15;
        Sound_StopVoice(sound, 0, 15);
        Battle *current = saved.pointer;
        current->trackPending = 1;
        current->trackFade = fadeTicks;
    }
}
