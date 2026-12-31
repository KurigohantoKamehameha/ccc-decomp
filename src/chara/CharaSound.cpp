#include "game/addr.h"
#include "game/chara_sound_funcs.h"
#include "game/se_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

typedef struct Group {
    short offset;
    signed char last;
    signed char group;
} Group;

typedef struct Cue {
    short flags;
    short id;
    short cue;
} Cue;

extern "C" {
extern const Group g_CharaSeGroups[31];
extern const Cue g_CharaSeCues[417];
}

int CharaSound_PlaySe(int groupId, int id, int position, int volume, int pan)
{
    const Cue *found = 0;
    const Cue *list = 0;
    int last = 0;
    int index = 0;
    const Group *group = g_CharaSeGroups;
    do {
        if (group->group == groupId) {
            list = g_CharaSeCues + group->offset;
            last = group->last;
            break;
        }
        ++index;
        ++group;
    } while (index < 31);
    if (list) {
        int invalid = last < 0;
        if (!invalid) {
            int i = 0;
            int offset = 0;
            const Cue *entry = list;
            do {
                if (entry->id == id) {
                    found = (const Cue *)((UAddr)list + offset);
                    break;
                }
                ++i;
                offset += sizeof(Cue);
                ++entry;
            } while (i <= last);
        }
    }

    int result = 0xFF;
    if (!found) {
        return result;
    }
    {
        int channel = 0;
        int finalPan = pan;
        int finalVolume = volume;
        void *sound = g_Sound;
        const SoundEffect *effect = &g_SeTable[found->cue];
        return Sound_PlaySe(
            (Sound *)sound, effect->bank, effect->program, effect->tone, channel, position, finalVolume, finalPan);
    }
}

extern "C" {
extern const Group g_CharaVoiceGroups[34];
extern const Cue g_CharaVoiceCues[1138];
}

int CharaSound_PlayVoice(int groupId, int id, int pan, int volume)
{
    const Cue *found = 0;
    const Cue *list = 0;
    int last = 0;
    int index = 0;
    const Group *group = g_CharaVoiceGroups;
    do {
        if (group->group == groupId) {
            list = g_CharaVoiceCues + group->offset;
            last = group->last;
            break;
        }
        ++index;
        ++group;
    } while (index < 34);
    if (list) {
        int invalid = last < 0;
        if (!invalid) {
            int i = 0;
            int offset = 0;
            const Cue *entry = list;
            do {
                if (entry->id == id) {
                    found = (const Cue *)((UAddr)list + offset);
                    break;
                }
                ++i;
                offset += sizeof(Cue);
                ++entry;
            } while (i <= last);
        }
    }

    int result = 0xFF;
    if (!found) {
        return result;
    }
    {
        int channel = 0;
        int cue = found->cue;
        int finalVolume = volume;
        int finalPan = pan;
        void *sound = g_Sound;
        return Sound_PlayVoice((Sound *)sound, cue, 1, channel, finalPan, finalVolume);
    }
}
