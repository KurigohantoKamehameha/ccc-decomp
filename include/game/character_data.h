#ifndef GAME_CHARACTER_DATA_H
#define GAME_CHARACTER_DATA_H

typedef struct CharacterData CharacterData;

#ifdef __cplusplus
extern "C" {
#endif
extern void func_088FB184(void *);
extern int func_08821F2C(int);
extern char D_08B64458[256][5];
extern CharacterData *CharaData_Find(int);
#ifdef __cplusplus
}
#endif

struct CharacterData {
    int id, group;
    unsigned flags;
    int f0C, f10;
    void *file;
    int f18, f1C;
    char resource[0x230];
    void *parts[8];
    int f270, f274;
    CharacterData *owner;
    char pad27C[0x14];

#ifdef __cplusplus
    CharacterData() { func_088FB184(resource); }
#endif
};

#endif
