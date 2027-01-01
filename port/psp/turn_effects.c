#include "turn_kinds.h"

#ifdef TURNS_FILES

#include <string.h>

#define CHUNK_SIZE 0x20
#define ENTRY_SIZE 14
#define LAST_FRAME 0x4000

enum {
    CHUNK_END,
    CHUNK_EFFECT,
    CHUNK_MODEL,
    CHUNK_MOTION,
    CHUNK_TEXTURE
};

enum {
    POSITION,
    SHAPE,
    DIRECTION,
    RATE,
    TEXTURE,
    SCALE,
    SPEED,
    COLOR,
    ROTATION,
    FORCE,
    OFFSET,
    UV,
    KEY_KINDS
};

// What stands in front of the first key, from its end, and what follows a key's frame and tag
typedef struct KeyLayout {
    uint8_t optionAt, headWords, headHalves, halvesEnd;
    uint8_t halves, words;
} KeyLayout;

static const KeyLayout s_Keys[KEY_KINDS] = {
    [POSITION] = {0, 0, 1, 0, 0, 3},
    [SHAPE] = {8, 0, 2, 0, 0, 6},
    [DIRECTION] = {8, 0, 2, 0, 0, 5},
    [RATE] = {0, 0, 0, 0, 2, 1},
    [TEXTURE] = {0, 0, 2, 0, 2, 0},
    [SCALE] = {0, 4, 0, 0, 0, 3},
    [SPEED] = {0, 1, 0, 0, 0, 1},
    [COLOR] = {0, 4, 2, 16, 4, 0},
    [ROTATION] = {20, 3, 2, 12, 0, 3},
    [FORCE] = {0, 1, 2, 4, 0, 4},
    [OFFSET] = {0, 0, 1, 0, 0, 3},
    [UV] = {0, 0, 1, 0, 0, 2},
};

static void TurnKeys(TurnFile *file, int at, int kind)
{
    const KeyLayout *layout = &s_Keys[kind];
    if (!at)
        return;
    // Older effects do not have it: the end of the keys before is in its place.
    if (layout->optionAt && Turn_Get4(file, at - layout->optionAt) < LAST_FRAME)
        Turn_Words(file, at - layout->optionAt, 1);
    Turn_Words(file, at - layout->headWords * 4, layout->headWords);
    Turn_Halves(file, at - layout->halvesEnd - layout->headHalves * 2, layout->headHalves);
    if (kind == TEXTURE) {
        TurnKeys(file, Turn_Get2(file, at - 4), UV);
        TurnKeys(file, Turn_Get2(file, at - 2), UV);
    }
    while (!file->wrong && Turn_Get2(file, at) != LAST_FRAME) {
        Turn_Halves(file, at, 1);
        Turn_Bytes(file, at + 2, 2);
        Turn_Words(file, at + 4, 1);
        Turn_Halves(file, at + 8, layout->halves);
        Turn_Words(file, at + 8 + layout->halves * 2, layout->words);
        at += 8 + layout->halves * 2 + layout->words * 4;
    }
    Turn_Halves(file, at, 1);
}

static void TurnEmitter(TurnFile *file, int at)
{
    int i;
    Turn_Halves(file, at, 2);
    Turn_Words(file, at + 4, 1);
    Turn_Halves(file, at + 8, 12);
    for (i = 0; i <= OFFSET; i++)
        TurnKeys(file, Turn_Get2(file, at + 10 + i * 2), i);
}

static void TurnEffect(TurnFile *file)
{
    int track = Turn_Get2(file, 0);
    const int light = Turn_Get2(file, track - 2);
    Turn_Halves(file, 0, 2);
    Turn_Halves(file, track - 4, 2);
    if (light)
        Turn_Words(file, light, 3);
    for (; !file->wrong && Turn_Get2(file, track) != LAST_FRAME; track += 6) {
        int entry = Turn_Get2(file, track + 2);
        Turn_Halves(file, track, 3);
        for (; !file->wrong && Turn_Get2(file, entry) < LAST_FRAME; entry += ENTRY_SIZE) {
            const int data = Turn_Get2(file, entry + 4);
            const int fade = Turn_Get2(file, entry + 10);
            Turn_Halves(file, entry, 3);
            Turn_Bytes(file, entry + 6, 4);
            Turn_Halves(file, entry + 10, 1);
            Turn_Bytes(file, entry + 12, 2);
            if (fade)
                Turn_Words(file, fade, 4);
            if (data)
                TurnEmitter(file, data);
        }
        Turn_Halves(file, entry, 1);
    }
    Turn_Halves(file, track, 1);
}

void Turn_EffectPack(TurnFile *file)
{
    int at = 0x10;
    Turn_Bytes(file, 0, 4);
    Turn_Halves(file, 4, 1);
    Turn_Bytes(file, 6, 10);
    while (!file->wrong) {
        static const TurnKind kinds[] = {0, TurnEffect, Turn_Model, 0, Turn_Texture};
        const int size = Turn_Get4(file, at);
        char name[CHUNK_SIZE - 8 + 1] = "";
        int type;
        Turn_Words(file, at, 1);
        Turn_Bytes(file, at + 4, CHUNK_SIZE - 4);
        if (file->wrong)
            return;
        type = file->data[at + 4];
        if (type == CHUNK_END)
            return;
        memcpy(name, file->data + at + 8, CHUNK_SIZE - 8);
        if (size < CHUNK_SIZE) {
            file->wrong = 1;
            return;
        }
        Turn_Part(name, type <= CHUNK_TEXTURE ? kinds[type] : 0, file, at + CHUNK_SIZE, size - CHUNK_SIZE);
        at += size;
    }
}

#endif
