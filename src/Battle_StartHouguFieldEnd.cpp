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



extern "C" Effect *g_BattleFadeEffect;
extern "C" Sound *g_Sound;
extern "C" void Sound_StopVoice(Sound *sound, int channel, int fadeTicks);

struct BattleReference {
    Battle *pointer;

    BattleReference(Battle *value) : pointer(value) {}
};

extern "C" void Battle_StartHouguFieldEnd(Battle *battle)
{
    battle->timeFlags |= 1;
    battle->freezeFrames = 10;
    g_BattleFadeEffect->frame = 0;
    g_BattleFadeEffect->mode = 5;
    g_BattleFadeEffect->color = 0xFFFFFF;
    g_BattleFadeEffect->first = -1;
    g_BattleFadeEffect->last = -1;

    Sound *sound = g_Sound;
    SoundTrack *stream = &sound->stream;
    if (stream->track != battle->track) {
        BattleReference saved(battle);
        int fadeTicks = 15;
        Sound_StopVoice(sound, 0, 15);
        Battle *current = saved.pointer;
        current->trackPending = 1;
        current->trackFade = fadeTicks;
    }
}
