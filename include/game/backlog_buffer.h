#ifndef GAME_BACKLOG_BUFFER_H
#define GAME_BACKLOG_BUFFER_H


typedef struct BacklogBuffer {
    int head;
    int capacity;
    int count;
    int fC;
    int font;
    const char *lines[1];
} BacklogBuffer;

#endif
