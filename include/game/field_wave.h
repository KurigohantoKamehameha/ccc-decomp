#ifndef GAME_FIELD_WAVE_H
#define GAME_FIELD_WAVE_H


typedef struct FieldWave {
    int on;
    float amplitude;
    float speed;
    int phase;
    int step;
    int color;
    int flash;
    float fade;
    float steps;
} FieldWave;

typedef struct FieldFog {
    int on;
    int color;
    float near;
    float far;
    int f10;
} FieldFog;

typedef struct FieldSettings {
    FieldWave wave;
    FieldFog fog;
    int bloomOn;
    int bloomBrightness;
    int bloomSmoothing;
    int bloomAlpha;
} FieldSettings;

#endif
