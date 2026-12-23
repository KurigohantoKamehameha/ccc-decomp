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

struct Battle {
    char pad[0x320];
    int track;
    char pad324[0x24];
    int flags;
    int frame;
    char pad350[0xD0];
    unsigned char fadeActive;
    int fadeTicks;
};

extern "C" Effect *D_08A286B8;
extern "C" Sound *g_Sound;
extern "C" void Sound_StopVoice(Sound *sound, int channel, int fadeTicks);

struct BattleReference {
    Battle *pointer;

    BattleReference(Battle *value) : pointer(value) {}
};

extern "C" void func_08838358(Battle *battle)
{
    battle->flags |= 1;
    battle->frame = 10;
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
        current->fadeActive = 1;
        current->fadeTicks = fadeTicks;
    }
}
