#ifndef GAME_SOUND_BANK_LIST_H
#define GAME_SOUND_BANK_LIST_H

#include "game/ref.h"

typedef struct SoundBankRef {
    int id;
} SoundBankRef;

typedef struct SoundBankList {
    int count;
    REF(REF(SoundBankRef)) items;
} SoundBankList;

#endif
