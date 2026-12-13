typedef struct {
    char pad[0x18];
    int kind;
} Unit;

typedef struct {
    char pad[0xB8];
    void *context;
    char padBC[0x38];
    Unit *units[4];
    char pad104[0x218];
    int previousTrack;
    int nextTrack;
} Battle;

typedef struct {
    char pad[0x20];
    int track;
} SoundTrack;

typedef struct {
    int field0;
    SoundTrack stream;
} Sound;

extern Sound *g_Sound;
extern int func_088331D0(void *context, int second, int first);
extern int Sound_PlayVoice(Sound *sound, int track, int channel, unsigned char pan, int options, int volume);

void func_0884EBB8(Battle *battle)
{
    SoundTrack *stream = &g_Sound->stream;
    battle->previousTrack = stream->track;

    Unit **units = battle->units;
    Unit *secondUnit = units[1];
    int second = -1;
    if (secondUnit) {
        second = secondUnit->kind;
    }
    Unit *firstUnit = units[0];
    int first = -1;
    if (firstUnit) {
        first = firstUnit->kind;
    }

    int track = func_088331D0(battle->context, second, first);
    if (battle->previousTrack != track) {
        int pan = 0;
        Sound_PlayVoice(g_Sound, track, 0, pan, 0, 0x7F);
    } else {
        battle->previousTrack = -1;
    }
    battle->nextTrack = track;
}
