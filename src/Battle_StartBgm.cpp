#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
typedef struct SoundTrack
{
    char pad[0x20];
    int track;
} SoundTrack;

void Battle_StartBgm(Battle *battle)
{
    SoundTrack *stream = &(*(SoundTrack *)&g_Sound->channels);
    battle->savedTrack = stream->track;

    BattleUnit **units = battle->units;
    BattleUnit *secondUnit = units[1];
    int second = -1;
    if (secondUnit) {
        second = secondUnit->kind;
    }
    BattleUnit *firstUnit = units[0];
    int first = -1;
    if (firstUnit) {
        first = firstUnit->kind;
    }

    int track = BattleBgm_Find((int)((void *)battle->battleArea), second, first);
    if (battle->savedTrack != track) {
        int pan = 0;
        Sound_PlayVoice((SoundView *)g_Sound, (int)((char *)track), 0, pan, 0, 0x7F);
    } else {
        battle->savedTrack = -1;
    }
    battle->track = track;
}
}
