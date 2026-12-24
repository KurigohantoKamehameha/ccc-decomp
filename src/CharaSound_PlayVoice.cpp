#include "game/chara_sound_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

extern "C" {
typedef struct Group
{
    short offset;
    signed char last;
    signed char group;
} Group;

typedef struct Cue
{
    short flags;
    short id;
    short cue;
} Cue;

extern const Group g_CharaVoiceGroups[34];
extern const Cue g_CharaVoiceCues[1138];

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
                    found = (const Cue *)((unsigned int)list + offset);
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
        return Sound_PlayVoice((SoundView *)sound, cue, 1, channel, finalPan, finalVolume);
    }
}
}
