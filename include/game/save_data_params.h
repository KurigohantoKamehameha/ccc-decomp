#ifndef GAME_SAVE_DATA_PARAMS_H
#define GAME_SAVE_DATA_PARAMS_H

#include "game/ref.h"

// Values of the PSP's save data dialog
enum SaveDataMode {
    SAVE_DATA_LIST_LOAD = 4,
    SAVE_DATA_LIST_SAVE = 5,
    SAVE_DATA_LIST_DELETE = 7,
    SAVE_DATA_FOCUS_LATEST = 3
};

typedef struct SaveDataFile {
    REF(void) buffer;
    int bufferSize;
    int size;
    int unused;
} SaveDataFile;

typedef struct SaveDataParams {
    unsigned int size;
    int language;
    int buttonSwap;
    int graphicsThread;
    int accessThread;
    int fontThread;
    int soundThread;
    int result;
    char pad20[0x10];
    int mode;
    int pad34;
    int overwriteMode;
    char gameName[0x10];
    char saveName[0x14];
    REF(const void) saveNameList;
    char fileName[0x10];
    REF(void) dataBuf;
    unsigned int dataBufSize;
    unsigned int dataSize;
    char title[0x80];
    char saveTitle[0x80];
    char detail[0x400];
    unsigned char parentalLevel;
    char pad581[0x3];
    SaveDataFile icon0;
    SaveDataFile icon1;
    SaveDataFile picture;
    SaveDataFile sound;
    REF(SaveDataFile) newData;
    int focus;
    char pad5CC[0x10];
    unsigned char key[0x10];
    int secureVersion;
    char pad5F0[0x10];
} SaveDataParams;

#endif
