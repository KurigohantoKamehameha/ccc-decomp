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

#endif
