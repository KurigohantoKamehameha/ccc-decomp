#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_bgm_funcs.h"
#include "game/battle_funcs.h"
#include "game/sound_funcs.h"

extern "C" {
typedef struct SoundTrack
{
    char pad[0x20];
    int track;
} SoundTrack;

typedef struct Sound
{
    int field0;
    SoundTrack stream;
} Sound;

extern Sound *g_Sound;

void Battle_StartBgm(Battle *battle)
{
    SoundTrack *stream = &g_Sound->stream;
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
