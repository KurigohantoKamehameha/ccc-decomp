#ifndef GAME_MOVIE_PLAYBACK_H
#define GAME_MOVIE_PLAYBACK_H


typedef struct MoviePlayback {
    unsigned char skipping;
    char pad1[0x3];
    int fadeFrame;
} MoviePlayback;

#endif
