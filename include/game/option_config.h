#ifndef GAME_OPTION_CONFIG_H
#define GAME_OPTION_CONFIG_H

typedef struct OptionConfig {
    int messageSpeed;
    unsigned char voiceEnabled;
    char pad5[0x3];
    int bgmVolume;
    int voiceVolume;
    unsigned char cameraReversed;
    char pad11[0x3];
    int difficulty;
    unsigned char useSavedData;
} OptionConfig;

#endif
