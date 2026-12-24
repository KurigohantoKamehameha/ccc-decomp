#ifndef GAME_EFFECT_RENDER_H
#define GAME_EFFECT_RENDER_H


typedef struct EffectRenderContext {
    void *emitter;
    void *pack;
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
