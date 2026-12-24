#include "game/battle.h"

struct Effect {
    int mode;
    int frame;
    int color;
    int first;
    int field10;
    int last;
};

struct SoundTrack {
    char pad[0x20];
    int track;
};

struct Sound {
    int field0;
    SoundTrack stream;
};



extern "C" Effect *D_08A286B8;
extern "C" Sound *g_Sound;
extern "C" void Sound_StopVoice(Sound *sound, int channel, int fadeTicks);

struct BattleReference {
    Battle *pointer;

    BattleReference(Battle *value) : pointer(value) {}
};

extern "C" void Battle_StartHouguFieldEnd(Battle *battle)
{
    battle->f348 |= 1;
    battle->f34C = 10;
    D_08A286B8->frame = 0;
    D_08A286B8->mode = 5;
    D_08A286B8->color = 0xFFFFFF;
    D_08A286B8->first = -1;
    D_08A286B8->last = -1;

    Sound *sound = g_Sound;
    SoundTrack *stream = &sound->stream;
    if (stream->track != battle->track) {
        BattleReference saved(battle);
        int fadeTicks = 15;
        Sound_StopVoice(sound, 0, 15);
        Battle *current = saved.pointer;
        current->trackPending = 1;
        current->f424 = fadeTicks;
    }
}
