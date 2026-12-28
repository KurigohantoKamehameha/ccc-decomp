#ifndef GAME_MOVIE_STREAM_PAIR_H
#define GAME_MOVIE_STREAM_PAIR_H

typedef struct MovieAu {
    int f0;
    int pts;
} MovieAu;

typedef struct MovieStreamPair {
    void *videoStream;
    MovieAu *videoAu;
    void *audioStream;
    MovieAu *audioAu;
} MovieStreamPair;

#endif
