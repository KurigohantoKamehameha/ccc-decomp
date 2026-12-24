#ifndef GAME_SOUND_BANK_LIST_H
#define GAME_SOUND_BANK_LIST_H

typedef struct SoundBankList {
    int count;
    struct SoundBankRef **items;
} SoundBankList;

#endif
