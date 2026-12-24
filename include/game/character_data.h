#ifndef GAME_CHARACTER_DATA_H
#define GAME_CHARACTER_DATA_H

typedef struct CharacterData CharacterData;

#ifdef __cplusplus
extern "C" {
#endif
extern void Model_Ctor(void *);
extern int CharaId_GetBase(int);
extern char g_CharaNames[256][5];
extern CharacterData *CharaData_Find(int);
#ifdef __cplusplus
}
#endif

struct CharacterData {
    int id, group;
    unsigned flags;
    int variant, costume;
    void *file;
    int f18, effectPack;
    char resource[0x230];
    void *motionPaks[8];
    int uvAnimPak, texBank;
    CharacterData *owner;
    char pad27C[0x14];

#ifdef __cplusplus
    CharacterData() { Model_Ctor(resource); }
#endif
};

#endif
