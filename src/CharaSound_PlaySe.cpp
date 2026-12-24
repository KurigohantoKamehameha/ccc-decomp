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

typedef struct SoundEffect
{
    int bank;
    int cue;
    int priority;
} SoundEffect;

extern const Group g_CharaSeGroups[31];
extern const Cue g_CharaSeCues[417];
extern const SoundEffect g_SeTable[849];
extern void *g_Sound;
extern int Sound_PlaySe(void *, int, int, int, unsigned char, int, int, int);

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
        int finalPan = pan;
        int finalVolume = volume;
        void *sound = g_Sound;
        const SoundEffect *effect = &g_SeTable[found->cue];
        return Sound_PlaySe(
            sound, effect->bank, effect->cue, effect->priority, channel, position, finalVolume, finalPan);
    }
}
}
