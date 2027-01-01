// A save is the game's memory as it is, in the order of the PSP, so that the PC and the PSP can read it.
#include "turn_kinds.h"
#include "../compat/turn.h"

#if __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__

#include <stddef.h>
#include <string.h>

#include "game/save.h"
#include "game/actor_params.h"

enum {
    HEAD = 8,
    SAVE_WORDS = 0x67410 / 4,
    // Behind the save lies a second one without its first part, as it was at the last checkpoint.
    CHECKPOINT = 0x33A34,
    CHECKPOINT_START = offsetof(Save, startFlags),
    // What the last checkpoint keeps of the characters
    SNAPSHOT = 0x32F1C
};

typedef struct Part {
    int at, end;
    int size;
} Part;

// Everything else is numbers of 4 bytes.
static const Part s_Parts[] = {
    {offsetof(Save, playTime), offsetof(Save, playerId), 8},
    {offsetof(Save, glassColor), offsetof(Save, servantId), 2},
    {offsetof(Save, familyName), offsetof(Save, playerProfile), 1},
    {offsetof(Save, masterId), offsetof(Save, totalExp), 2},
    {offsetof(Save, servantParam), offsetof(Save, servantParam) + offsetof(ServantParam, baseHp), 2},
    {offsetof(Save, servantParam) + offsetof(ServantParam, baseMp), offsetof(Save, servantMaxHp), 2},
    {offsetof(Save, servantParam) + offsetof(ServantParam, luck), offsetof(Save, charaBits), 2},
    {SNAPSHOT, SNAPSHOT + 0x18 + offsetof(ServantParam, baseHp), 2},
    {SNAPSHOT + 0x18 + offsetof(ServantParam, baseMp), SNAPSHOT + 0x18 + offsetof(ServantParam, maxHp), 2},
    {SNAPSHOT + 0x18 + offsetof(ServantParam, luck), SNAPSHOT + 0x18 + sizeof(ServantParam), 2},
};

static int GetSize(int at)
{
    size_t i;
    if (at >= CHECKPOINT && at < 2 * CHECKPOINT - CHECKPOINT_START)
        at -= CHECKPOINT - CHECKPOINT_START;
    for (i = 0; i < sizeof(s_Parts) / sizeof(s_Parts[0]); i++) {
        if (at >= s_Parts[i].at && at < s_Parts[i].end)
            return s_Parts[i].size;
    }
    return 4;
}

void Turn_Save(void *data)
{
    uint8_t *bytes = (uint8_t *)data + HEAD;
    int at, size, i;
    for (at = 0; at < SAVE_WORDS * 4; at += size) {
        size = GetSize(at);
        for (i = 0; i < size / 2; i++) {
            const uint8_t byte = bytes[at + i];
            bytes[at + i] = bytes[at + size - 1 - i];
            bytes[at + size - 1 - i] = byte;
        }
    }
}

#endif
