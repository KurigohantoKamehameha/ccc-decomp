#ifndef GAME_SOUND_BANK_LIST_H
#define GAME_SOUND_BANK_LIST_H

typedef struct SoundBankRef {
    int id;
} SoundBankRef;

typedef struct SoundBankList {
    int count;
    SoundBankRef **items;
} SoundBankList;

#endif
