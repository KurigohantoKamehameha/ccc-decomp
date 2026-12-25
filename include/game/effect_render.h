#ifndef GAME_EFFECT_RENDER_H
#define GAME_EFFECT_RENDER_H


typedef struct EffectPack EffectPack;
typedef struct Emitter Emitter;

typedef struct EffectRenderContext {
    Emitter *emitter;
    EffectPack *pack;
    int mode;
    int kind;
    int space;
    unsigned char follow;
    char pad15[0x3];
    int noScale;
    int ofsScale;
    int useScale;
    int forceVisible;
    void *color;
} EffectRenderContext;

#endif
