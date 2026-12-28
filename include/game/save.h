#ifndef GAME_SAVE_H
#define GAME_SAVE_H

enum SaveStartFlag {
    SAVE_START_AT_POSITION = 0x1,
    SAVE_START_AT_AREA = 0x2,
    SAVE_START_NEW_GAME_PLUS = 0x4
};

enum ResumeMode {
    RESUME_AT_AREA = 0,
    RESUME_AT_POSITION = 1,
    RESUME_CLEARED = 2
};

enum MessageSpeed {
    MESSAGE_SLOW = 0,
    MESSAGE_NORMAL = 1,
    MESSAGE_FAST = 2,
    MESSAGE_INSTANT = 3
};

typedef struct SaveConfig {
    int messageSpeed;
    int voiceEnabled;
    int bgmVolume;
    int voiceVolume;
    int cameraReversed;
    int difficulty;
    int useSavedData;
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
    int playerId;
    int playerOutfit;
    int costumePart0;
    int costumePart1;
    int costumePart2;
    short glassColor;
    short legColor;
    short accessoryFlags;
    short accessoryFlags2;
    int servantId;
    int servantCostume;
    int clearCount;
    int resumeArea;
    int resumeEntryPoint;
    int chosenServantId;
    int chosenServantCostume;
    SaveConfig config;
    int startFlags;
    int checkpointRound;
    int checkpointArea;
    int chapter;
    int f6C;
    int money;
    int f74;
    int battleCount;
    int f7C;
    int f80;
    int objective;
    char familyName[0xC];
    char givenName[0xC];
    char nickName[0xC];
    int playerProfile;
    char padB0[0xC4 - 0xB0];
    InvSlot inv[0x180];
    short masterId;
    short servantLevel;
    char padCC8[0xCCC - 0xCC8];
    short paramPoints;
    short equip0Category;
    short equip0Id;
    short equip1Category;
    short equip1Id;
    short masterMaxMp;
    short masterMp;
    short padCDA;
    int totalExp;
    int nextExp;
    int enemyKills[1];
    char padCE8[0xE9C - 0xCE8];
    int newParamPoints;
    float resumeX;
    float resumeY;
    float resumeZ;
    float resumeYaw;
    char servantParam[0xEF8 - 0xEB0];
    int servantMaxHp;
    int servantMaxMp;
    int servantHp;
    int servantMp;
    char padF08[0xF1C - 0xF08];
    SaveCharaBits charaBits[1];
} Save;

extern Save g_Save;

typedef struct GameState {
    int pauseMode;
    unsigned int flags;
    int nextArea;
    int fC;
    int entryPoint;
    int fieldId;
    int startArea;
    int area;
    int f20;
    int serial;
    int aiValue;
    int nextState;
    int demoId;
    int screenParams[10];
} GameState;

extern GameState g_GameState;

#endif
