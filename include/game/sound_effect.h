#ifndef GAME_SOUND_EFFECT_H
#define GAME_SOUND_EFFECT_H

// cue is the program in the bank and priority the tone to play, despite their names.
typedef struct SoundEffect {
    int bank;
    int cue;
    int priority;
} SoundEffect;

#endif
