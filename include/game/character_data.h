#ifndef GAME_CHARACTER_DATA_H
#define GAME_CHARACTER_DATA_H

#include "game/ref.h"
#include "game/model_funcs.h"

typedef struct CharacterData CharacterData;

#ifdef __cplusplus
extern "C" {
#endif
extern char g_CharaNames[256][5];
#ifdef __cplusplus
}
#endif

#include "game/dlist.h"

struct CharacterData {
    int id, group;
    unsigned flags;
    int variant, costume;
    REF(void) file;
    int f18, effectPack;
    char resource[0x230];
    REF(void) motionPaks[8];
    REF(void) uvAnimPak;
    REF(void) texBank;
    DListNode node;
    char pad284[0xC];

#ifdef __cplusplus
    CharacterData() { Model_Ctor(resource); }
#endif
};

#endif
