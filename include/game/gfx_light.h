#ifndef GAME_GFX_LIGHT_H
#define GAME_GFX_LIGHT_H


typedef struct GfxLight {
    unsigned char index;
    unsigned char type;
    unsigned char components;
    unsigned char pad3;
    int color;
    float x;
    float y;
    float z;
} GfxLight;

#endif
