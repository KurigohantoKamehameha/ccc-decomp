#ifndef GAME_STATE_PROP_H
#define GAME_STATE_PROP_H

typedef struct Pmf {
    short delta;
    short index;
    void *fn;
} Pmf;

typedef struct StateProp {
    Pmf cur;
    Pmf prev;
    int phase;
} StateProp;

#endif
