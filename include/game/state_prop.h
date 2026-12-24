#ifndef GAME_STATE_PROP_H
#define GAME_STATE_PROP_H

typedef struct Pmf {
    short delta;
    short index;
    void *fn;
} Pmf;

typedef struct MethodPtr {
    int offset;
    void *fn;
} MethodPtr;

typedef struct StateProp {
    Pmf cur;
    Pmf prev;
    int phase;
} StateProp;

#endif
