#ifndef GAME_EMITTER_ENTRY_H
#define GAME_EMITTER_ENTRY_H


typedef struct EmitterEntry {
    unsigned short startTime;
    unsigned short endTime;
    unsigned short dataOffset;
    signed char parentIndex;
    signed char followMode;
    signed char priority;
    signed char f9;
    unsigned short depthFadeOffset;
    signed char fC;
    signed char blendMode;
} EmitterEntry;

#endif
