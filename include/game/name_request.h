#ifndef GAME_NAME_REQUEST_H
#define GAME_NAME_REQUEST_H

typedef struct NameRequest {
    int index;
    char last[12], first[12], nick[12];
    unsigned char x, y;
} NameRequest;

typedef struct NameScreen {
    char pad[0x2A8];
    char state[0x14];
    NameRequest request;
    char gap2E8[0x40];
    int first, last, nick;
    char gap334[0xC];
    unsigned char nextField;
} NameScreen;

extern int Se_Play(int);
extern void NameEntry_SetParam(void *, NameRequest *);
extern const char *g_NameEntryBlankChar;
extern int memcmp(const void *, const void *, unsigned);
extern void *memcpy(void *, const void *, unsigned);

#endif
