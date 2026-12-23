#ifndef GAME_SAVE_H
#define GAME_SAVE_H

typedef struct SaveConfig {
    int messageSpeed;
    int f44;
    int f48;
    int f4C;
    int f50;
    int difficulty;
    int f58;
} SaveConfig;

typedef struct InvSlot {
    unsigned int flags;
    int count;
} InvSlot;

typedef struct SaveCharaBits {
    unsigned int bits[0xA0 * 2];
    char pad500[0xC80 - 0x500];
} SaveCharaBits;

typedef struct Save {
    unsigned long long playTime;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    short f1C;
    short f1E;
    short f20;
    short f22;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    SaveConfig config;
    int f5C;
    int f60;
    int f64;
    int chapter;
    int f6C;
    int money;
    int f74;
    int f78;
    int f7C;
    int f80;
    int f84;
    char familyName[0xC];
    char givenName[0xC];
    char nickName[0xC];
    int lang;
    char padB0[0xC4 - 0xB0];
    InvSlot inv[0x180];
    short fCC4;
    short servantLevel;
    char padCC8[0xCCC - 0xCC8];
    short fCCC;
    short fCCE;
    short fCD0;
    short fCD2;
    short fCD4;
    short fCD6;
    short fCD8;
    short padCDA;
    int fCDC;
    int fCE0;
    int enemyKills[1];
    char padCE8[0xE9C - 0xCE8];
    int fE9C;
    float fEA0[4];
    char servantParam[0xEF8 - 0xEB0];
    int fEF8;
    int fEFC;
    int fF00;
    int fF04;
    char padF08[0xF1C - 0xF08];
    SaveCharaBits charaBits[1];
} Save;

extern Save g_Save;

typedef struct GameState {
    int f0;
    unsigned int flags;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int area;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int ev[10];
} GameState;

extern GameState g_GameState;

#endif
