#ifndef GAME_CHARACTER_ASSETS_H
#define GAME_CHARACTER_ASSETS_H

typedef struct CharacterAssets {
    char playerPack[128];
    char playerTexture[128];
    char partnerPack[128];
    char partnerTexture[128];
    unsigned int playerId;
    unsigned int partnerId;
    int state;
} CharacterAssets;

#endif
